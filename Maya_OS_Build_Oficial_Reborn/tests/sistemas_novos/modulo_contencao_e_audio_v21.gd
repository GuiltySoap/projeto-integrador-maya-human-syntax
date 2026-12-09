extends ModuloDeTeste
## Módulo 12 (regressão v2.1/v2.2): protocolo secreto de contenção da Maya (`parar_acoes_maya` e `deletar_maya`),
## reset seguro de conquistas (`SistemaConquistas.resetar`) e isolamento de trilhas BGM de epílogo/créditos em relação ao clímax da Task 9.


func executar(banca_do_executor: BancaDeTestes) -> void:
	banca = banca_do_executor
	_isolar_configuracoes()
	_testar_reset_de_conquistas()
	_testar_protocolo_parar_e_deletar_maya()
	_testar_isolamento_bgm_epilogos()
	_restaurar_configuracoes()
	await get_tree().process_frame


func _testar_reset_de_conquistas() -> void:
	_secao("Conquistas: desbloqueio, catálogo e reset seguro em memória")
	SistemaPersistencia.habilitado = false
	SistemaConquistas.resetar()
	_igual(SistemaConquistas.contagem(), 0, "após resetar, contagem de conquistas é zero")
	_ok(not SistemaConquistas.definicao("final_maya_deletada").is_empty(), "conquista secreta 'final_maya_deletada' existe no catálogo")
	var desbloqueou: bool = SistemaConquistas.desbloquear("final_maya_deletada", true)
	_ok(desbloqueou, "desbloquear 'final_maya_deletada' funciona")
	_ok(SistemaConquistas.esta_desbloqueada("final_maya_deletada"), "conquista consta como desbloqueada")
	_ok(SistemaConquistas.contagem() >= 1, "contagem aumenta após desbloqueio")
	SistemaConquistas.resetar()
	_igual(SistemaConquistas.contagem(), 0, "resetar limpa conquistas desbloqueadas")
	_ok(not SistemaConquistas.esta_desbloqueada("final_maya_deletada"), "conquista volta ao estado bloqueado após reset")


func _testar_protocolo_parar_e_deletar_maya() -> void:
	_secao("Protocolo de emergência: parar processos da Maya e deletar núcleo maya-core")
	_novo_jogo("Tharcylo", "ele")
	Permissoes.permitir("permissao_organizacao_desktop", 5)
	Permissoes.permitir("permissao_gerenciamento_apps", 5)
	Permissoes.permitir("permissao_gerenciamento_mensageiro", 5)
	_igual(GerenciadorEstado.permissoes_ativas(), 3, "três permissões ativas antes da contenção")
	_ok(not GerenciadorNarrativa.deletar_maya("terminal"), "deletar_maya é recusado enquanto os processos da Maya ainda estão ativos")
	_igual(GerenciadorEstado.final_id, "", "nenhum final acionado quando deletar_maya é recusado")

	var res_parar: Dictionary = GerenciadorNarrativa.parar_acoes_maya("terminal")
	_ok(bool(res_parar.get("ok", false)), "parar_acoes_maya retorna ok = true")
	_igual(int(res_parar.get("revogadas", 0)), 3, "parar_acoes_maya revoga imediatamente as 3 permissões ativas")
	_igual(GerenciadorEstado.permissoes_ativas(), 0, "nenhuma permissão permanece ativa após parar_acoes_maya")
	_ok(GerenciadorEstado.tem_flag("maya_parada"), "flag 'maya_parada' é ativada")
	_ok(not Permissoes.maya_pode("permissao_gerenciamento_mensageiro"), "maya_pode retorna false quando maya_parada está ativa")
	var r_acao: Dictionary = Permissoes.agir_como_maya("permissao_gerenciamento_mensageiro", Callable())
	_ok(not bool(r_acao.get("ok", true)), "agir_como_maya recusa ações quando maya_parada está ativa")

	var no_protocolo: Dictionary = SistemaArquivosVirtual.obter_no("/sistema/.protocolo_emergencia.txt")
	var no_nucleo: Dictionary = SistemaArquivosVirtual.obter_no("/sistema/aplicativos/maya_core.txt")
	_ok(not no_protocolo.is_empty(), "pista oculta /sistema/.protocolo_emergencia.txt existe no VFS")
	_ok(not no_nucleo.is_empty(), "núcleo /sistema/aplicativos/maya_core.txt existe no VFS")

	var deletou: bool = GerenciadorNarrativa.deletar_maya("terminal")
	_ok(deletou, "deletar_maya sucede após parar_acoes_maya")
	_ok(GerenciadorEstado.tem_flag("maya_deletada"), "flag 'maya_deletada' é registrada")
	_igual(GerenciadorEstado.final_id, "maya_deletada", "final secreto 'maya_deletada' é acionado")
	_ok(not FluxoRoteiro.final_def("maya_deletada").is_empty(), "definição narrativa do final 'maya_deletada' existe em finais_v2.json")
	SistemaConquistas.resetar()


func _testar_isolamento_bgm_epilogos() -> void:
	_secao("Áudio de epílogos: nenhum dos 7 finais reutiliza a trilha de confronto da Task 9 (bgm_dia_5)")
	var f := FileAccess.open("res://core/data/audio_faixas.json", FileAccess.READ)
	_ok(f != null, "catálogo res://core/data/audio_faixas.json abre para leitura")
	if f == null:
		return
	var bruto: Variant = JSON.parse_string(f.get_as_text())
	f.close()
	_ok(bruto is Dictionary, "audio_faixas.json contém JSON válido")
	if not (bruto is Dictionary):
		return
	var dados: Dictionary = bruto as Dictionary
	var mapa_faixas: Dictionary = {}
	var lista: Variant = dados.get("faixas", [])
	if lista is Array:
		for item in (lista as Array):
			if item is Dictionary:
				var d: Dictionary = item as Dictionary
				mapa_faixas[str(d.get("id", ""))] = d
	var finais: Dictionary = dados.get("finais", {}) as Dictionary
	for id_final in ["aceitacao_total", "recusa_total", "meio_termo_1", "meio_termo_2", "rafael_1", "rafael_2", "maya_deletada"]:
		_ok(finais.has(id_final), "final '%s' possui trilha mapeada" % id_final)
		var id_faixa: String = str(finais.get(id_final, ""))
		var def_faixa: Dictionary = mapa_faixas.get(id_faixa, {}) as Dictionary
		var fb_id: String = str(def_faixa.get("fallback", ""))
		var def_fb: Dictionary = mapa_faixas.get(fb_id, {}) as Dictionary
		var arq_final: String = str(def_fb.get("arquivo", def_faixa.get("arquivo", "")))
		_ok(arq_final != "bgm_dia_5", "final '%s' usa trilha calma ('%s'), nunca bgm_dia_5 da Task 9" % [id_final, arq_final])
