# Monitor Termico e Mecanico de Baixo Custo para Transporte de Enxertos Hepaticos (SUS - Pernambuco)

**Autora:** Tamara Arruda  
**Status:** Validacao *in silico* concluida (8 cenarios logisticos) | Preparacao para ensaios em bancada  
**Licenca sugerida:** GNU GPLv3 (codigo-fonte) e CERN-OHL-S v2 (documentacao de hardware)

---

## Sobre o Projeto
Prototipo embarcado de baixo custo desenvolvido para monitorar continuamente a temperatura interna e eventos de impacto mecanico durante a preservacao fria estatica de enxertos hepaticos em deslocamentos logisticos representativos do Sistema Unico de Saude (SUS) em Pernambuco.

### Problema Clinico e Logistico
- **Faixa termica critica (0,5 C a 4,0 C):** Elevacoes acima de 4,0 C aceleram a deplecao de ATP e o risco de disfuncao precoce do enxerto; temperaturas <= 0,0 C favorecem congelamento focal e lesao biliar.
- **Impactos e baldeacoes:** Deslocamentos entre hospitais captadores da Regiao Metropolitana do Recife e polos do interior (Caruaru, Petrolina, Garanhuns, Serra Talhada) ate os centros transplantadores na capital envolvem trechos rodoviarios (BR-232/BR-101) e operacoes aereo-terrestres (Aeroporto dos Guararapes), submetendo a embalagem tripla (RDC Anvisa n 66/2009) a vibracoes, choques e variacoes termicas.

---

## Arquitetura de Hardware
- **Microcontrolador:** ESP32
- **Sensor de Temperatura:** DS18B20 (sonda digital a prova d'agua, pino GPIO 4)
- **Sensor Inercial (Acelerometro/Giroscopio):** MPU-6050 (barramento I2C: SDA GPIO 21, SCL GPIO 22)
- **Sinalizacao Local:** LED Verde (GPIO 18 - dentro da meta) e LED Vermelho (GPIO 19 - alerta ativo)

---

## Cenarios Simulados (*In Silico*)
0. **Manual:** Leitura direta dos sensores fisicos/virtuais.
1. **Recife Urbano Ideal:** Trajeto curto RMR (2,2 C, sem impacto).
2. **Tampa Mal Fechada:** Deriva termica lenta (2,0 C -> 5,2 C).
3. **Abertura de Tampa / Conferencia:** Oscilacao termica intermitente (2,4 C <-> 5,3 C).
4. **Contato Sutil com Gelo (Limiar Biliar):** Resfriamento abaixo de 0,5 C (-0,3 C).
5. **Eixo BR-232 (Interior -> Recife):** Calor ambiente elevado + trepidacao e buracos (>= 2,5 g).
6. **Aereo (GTA/PRF / Guararapes) + Ambulancia:** Vibracao continua + choque de pouso/baldeacao.
7. **Retencao em Transito:** Temperatura adequada (2,8 C), mas tempo de isquemia fria > 8,0 h.
8. **Falha Combinada Silenciosa:** Elevacao termica moderada (> 4,0 C) associada a frenagem brusca (>= 2,5 g).

---

## Destinacao e Licenciamento
Projeto autoral de interesse publico voltado a melhoria da seguranca logistica no transplante de orgaos pelo SUS. Qualquer derivacao ou ensaio tecnico colaborativo deve preservar o credito de autoria original e manter o codigo e o projeto abertos.
