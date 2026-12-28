---
name: play
description: Abre o Ridge Racer nativo (build\rr.exe deste projeto)
disable-model-invocation: true
allowed-tools: PowerShell(Start-Process *)
---

Abra o jogo com a ferramenta PowerShell, a partir da raiz deste repositório, com exatamente este comando:

```powershell
Start-Process -FilePath '.\build\rr.exe' -WorkingDirectory '.'
```

Não espere o jogo fechar, não compile e não faça outras verificações. Depois responda só "Jogo aberto."

Se o comando falhar porque o `rr.exe` não existe, diga que é preciso compilar com `build.bat`, na raiz do projeto, e ofereça-se para fazer isso.

Se houver argumentos a seguir, acrescente-os com `-ArgumentList` (opções no README do projeto): $ARGUMENTS
