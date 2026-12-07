# GBA Emulator para Xbox 360

Emulador de Game Boy Advance escrito do zero, para Xbox 360 RGH/JTAG (XDK).

**Estado: versão 0.1.** O núcleo passa na ROM de teste do projeto no PC.
A parte do Xbox 360 ainda **não foi compilada nem testada em console**, e
nenhum jogo comercial foi testado.

## Recursos
- CPU ARM7TDMI (ARM + THUMB), BIOS em alto nível (não precisa de arquivo de BIOS)
- Vídeo modos 0-5, sprites, rotação/escala, janelas, transparência, mosaico
- Som (4 canais PSG + 2 DirectSound), DMA, timers
- Saves SRAM, Flash 64/128 KB e EEPROM; 1 save state por jogo
- Não tem: relógio (RTC), cabo link, sensores

## Enviar para o GitHub usando só o telefone
1. No navegador, entre em github.com e crie um repositório vazio chamado
   `gba-emulator`, marcando "Add a README".
2. No repositório: **Code > Codespaces > Create codespace**.
3. Toque no menu > Upload e envie o `gba-emulator.zip`.
4. No terminal do Codespace:

       unzip -o gba-emulator.zip && cp -r gba-emulator/. . && rm -rf gba-emulator gba-emulator.zip
       git add -A && git commit -m "GBA Emulator 0.1" && git push

5. Abra a aba **Actions**: o fluxo "Testes" roda sozinho.

## Gerar o default.xex
O XDK é software da Microsoft: ele não vem aqui e os servidores do GitHub não o
têm. **Só com o telefone não dá para gerar o .xex.** É preciso um Windows com
Visual Studio 2010 + XDK (seu ou de um amigo):

- Direto: abrir `platform/xbox360/gba-emulator.sln`, Release / Xbox 360, Build.
- Pelo telefone: registrar esse PC como runner (Settings > Actions > Runners,
  etiqueta `xdk`) e depois tocar em **Actions > Build Xbox 360 > Run workflow**.
  Use um repositório privado: runner próprio em repositório público é arriscado.

## Instalar no console

    Hdd:\Emulators\GBA\
        default.xex
        roms\gbatest.gba
        saves\

## Controles
| Xbox 360 | GBA |
|---|---|
| A | A |
| B ou X | B |
| LB / RB | L / R |
| START / BACK | Start / Select |
| Direcional ou analógico esquerdo | Direcional |
| Clique do analógico direito (ou LT+RT) | Menu |

## ROM de teste
`roms/gbatest.gba` faz 9 autotestes (todos devem mostrar OK) e tem um mini jogo
de pegar moedas. O código está em `testrom/`.
Jogos comerciais não são incluídos: use cópias dos seus próprios cartuchos.
