# Simulador de Colisões Elásticas

Simulador gráfico de colisões elásticas entre bolas, em duas dimensões. Cada bola é um círculo que se move em linha reta; quando dois círculos se tocam, o programa troca as componentes da velocidade ao longo da reta que liga os centros e deixa a componente tangencial como estava. Com massas iguais, isso conserva a quantidade de movimento e a energia cinética do par.

O desenho usa a [SFML](https://www.sfml-dev.org/) 2.5 ou superior, inclusive a SFML 3. O repositório é [github.com/henriqueramalho1/elastic-collision-simulator](https://github.com/henriqueramalho1/elastic-collision-simulator).

Não há gravidade nem atrito. O tempo avança pela duração de cada quadro, em segundos. A velocidade está em pixels por segundo.

## Controles

A janela abre com 800×600 pixels e o título `Collider`.

| Ação | Efeito |
| --- | --- |
| Clique esquerdo | Cria uma bola azul de raio 50 px no cursor, com velocidade inicial (200, 100) px/s e massa 1. Há uma espera de 0,5 s entre ações. |
| Clique direito | Remove a última bola criada, com a mesma espera. |
| Fechar a janela | Encerra o programa. |

O terminal imprime, a cada contato, as velocidades e a energia cinética do par antes e depois da resposta. Como toda bola tem massa 1, o valor impresso é \(\tfrac{1}{2}|\vec{v}_1|^2 + \tfrac{1}{2}|\vec{v}_2|^2\).

## Física das colisões elásticas

Uma colisão elástica entre dois corpos é um choque em que não se perde energia mecânica para calor, som ou deformação permanente. Duas grandezas do par se conservam: a quantidade de movimento (momento linear) e a energia cinética.

A quantidade de movimento de um corpo é \(\vec{p} = m\vec{v}\). Para duas bolas, antes e depois do choque:

$$
m_1\vec{v}_1 + m_2\vec{v}_2 = m_1\vec{v}_1' + m_2\vec{v}_2'
$$

A energia cinética é

$$
K = \frac{1}{2} m_1 |\vec{v}_1|^2 + \frac{1}{2} m_2 |\vec{v}_2|^2
$$

e, numa colisão elástica,

$$
\frac{1}{2} m_1 |\vec{v}_1|^2 + \frac{1}{2} m_2 |\vec{v}_2|^2 = \frac{1}{2} m_1 |\vec{v}_1'|^2 + \frac{1}{2} m_2 |\vec{v}_2'|^2
$$

O apóstrofo marca a grandeza depois do choque. Essas duas leis não bastam, sozinhas, para achar \(\vec{v}_1'\) e \(\vec{v}_2'\) em duas dimensões (são três equações escalares e quatro incógnitas). O que fecha o problema, para esferas lisas, é que a força de contato aponta na direção da reta que une os centros. Só a componente da velocidade nessa direção muda. A componente perpendicular a ela, a tangencial, permanece.

### Colisão em uma dimensão

Se o movimento é só ao longo de uma reta, a solução que conserva as duas grandezas é

$$
v_1' = \frac{m_1 - m_2}{m_1 + m_2}\, v_1 + \frac{2 m_2}{m_1 + m_2}\, v_2
$$

$$
v_2' = \frac{2 m_1}{m_1 + m_2}\, v_1 + \frac{m_2 - m_1}{m_1 + m_2}\, v_2
$$

Dois casos usados por este simulador:

- **Massas iguais** (\(m_1 = m_2\)): as velocidades se trocam, \(v_1' = v_2\) e \(v_2' = v_1\).
- **Parede imóvel**, que corresponde a \(m_2 \to \infty\) e \(v_2 = 0\): a bola volta com a velocidade invertida, \(v_1' = -v_1\), e a parede não se move. A energia cinética da bola se conserva; a quantidade de movimento dela não, porque a parede absorve o impulso.

### Colisão em duas dimensões

O simulador é bidimensional. Sejam \(\vec{p}_1\) e \(\vec{p}_2\) as posições dos centros. A direção normal, do centro da bola 2 para o centro da bola 1, é o versor

$$
\hat{n} = \frac{\vec{p}_1 - \vec{p}_2}{|\vec{p}_1 - \vec{p}_2|}
$$

Um versor tangencial, perpendicular a \(\hat{n}\), é \(\hat{t} = (n_y,\ -n_x)\). As componentes normal e tangencial da velocidade da bola 1 são

$$
u_1 = \vec{v}_1 \cdot \hat{n}, \qquad \vec{v}_{1t} = (\vec{v}_1 \cdot \hat{t})\,\hat{t}
$$

e o mesmo para a bola 2, com índice 2. A colisão unidimensional acima vale para os escalares \(u_1\) e \(u_2\):

$$
u_1' = \frac{m_1 - m_2}{m_1 + m_2}\, u_1 + \frac{2 m_2}{m_1 + m_2}\, u_2
$$

$$
u_2' = \frac{2 m_1}{m_1 + m_2}\, u_1 + \frac{m_2 - m_1}{m_1 + m_2}\, u_2
$$

A velocidade depois do choque é a componente normal nova mais a tangencial antiga:

$$
\vec{v}_1' = u_1'\,\hat{n} + \vec{v}_{1t}, \qquad \vec{v}_2' = u_2'\,\hat{n} + \vec{v}_{2t}
$$

Quando \(m_1 = m_2\), isso se reduz a trocar as componentes normais e manter as tangenciais:

$$
\vec{v}_1' = u_2\,\hat{n} + \vec{v}_{1t}, \qquad \vec{v}_2' = u_1\,\hat{n} + \vec{v}_{2t}
$$

A soma \(m(u_1 + u_2)\) não muda, então a quantidade de movimento ao longo de \(\hat{n}\) se conserva. A soma dos quadrados \(u_1^2 + u_2^2\) também não muda, então a energia cinética se conserva. A parte tangencial não entra no choque.

### Detecção da colisão neste código

`GerenciadorColisoes::checkCollisions` percorre cada par de bolas uma vez (`i` com todo `j > i`). `testCollisions` calcula a distância entre os centros e considera que há contato quando os círculos se sobrepõem ou se tocam:

$$
|\vec{p}_1 - \vec{p}_2| \le r_1 + r_2
$$

Os raios vêm de `Bola::getRadius`. A posição usada é a posição lógica do centro, não um teste contínuo ao longo do trajeto. Se duas bolas atravessarem uma à outra no meio de um quadro (deslocamento maior que a soma dos raios), o contato pode passar despercebido. Com as velocidades iniciais deste programa e um quadro de cerca de 16 ms, o deslocamento fica em poucos pixels, bem menor que os diâmetros de 100 px, então esse atravessamento só aparece se um quadro demorar muito.

O teste não olha se as bolas estão se aproximando ou se afastando. Qualquer par sobreposto recebe a resposta abaixo, na ordem da lista, no mesmo quadro. Três bolas em contato ao mesmo tempo não são resolvidas como um único sistema: o segundo choque já usa a velocidade que saiu do primeiro.

### Resposta à colisão neste código

`resolveCollision` faz duas coisas.

Primeiro afasta os centros ao longo de \(\hat{n}\), para desfazer a penetração. Com \(\delta = r_1 + r_2 - |\vec{p}_1 - \vec{p}_2|\):

$$
\vec{p}_1 \leftarrow \vec{p}_1 + \frac{\delta}{2}\hat{n}, \qquad \vec{p}_2 \leftarrow \vec{p}_2 - \frac{\delta}{2}\hat{n}
$$

Cada bola anda metade da sobreposição. Isso é uma correção geométrica, não um impulso: evita que os círculos continuem dentro um do outro no quadro seguinte. O versor é calculado antes desse deslocamento.

Em seguida aplica o caso de massas iguais. `Bola` guarda `mass`, mas o valor é sempre `1` e a resposta não lê `getMass()`. Não há como criar bolas de massas diferentes. O código projeta as velocidades em \(\hat{n}\) e em \(\hat{t} = (n_y,\ -n_x)\) e monta

```cpp
newVel1 = projVel2 + perpendicularVel1;
newVel2 = projVel1 + perpendicularVel2;
```

que é exatamente \(\vec{v}_1' = u_2\hat{n} + \vec{v}_{1t}\) e \(\vec{v}_2' = u_1\hat{n} + \vec{v}_{2t}\).

Se os dois centros coincidirem, \(|\vec{p}_1 - \vec{p}_2| = 0\) e a normalização divide por zero. Com o afastamento acima, isso só ocorre se as bolas nascerem no mesmo ponto.

O movimento de um quadro para o outro está em `Bola::update`:

$$
\vec{p} \leftarrow \vec{p} + \vec{v}\,\Delta t
$$

`GerenciadorGrafico` mede \(\Delta t\) com `sf::Clock`, em segundos, no começo do quadro. A ordem em `Simulador::executar` é: atualizar \(\Delta t\), ler eventos, integrar as posições (e as bordas), resolver os choques entre bolas, desenhar.

### Bordas da janela

As paredes são o retângulo fixo de 800×600 px, o mesmo tamanho da janela na abertura. `Bola::update` mantém o centro a pelo menos um raio da borda. Se a bola atravessa a borda esquerda ou a direita, `x` é encostado no limite e \(v_x\) troca de sinal. Se atravessa a borda de cima ou a de baixo, o mesmo acontece com \(y\) e \(v_y\).

Isso é a colisão unidimensional contra uma parede imóvel: a componente perpendicular à parede inverte e a outra fica igual. A energia cinética da bola se conserva. Redimensionar a janela não move essas paredes; elas continuam em \(x = 0\), \(x = 800\), \(y = 0\) e \(y = 600\).

## Como compilar e executar

É preciso um compilador com C++17 (GCC 9 ou mais novo, Clang 9 ou mais novo, Apple Clang 12 ou mais novo), o CMake 3.16 ou mais novo, e a SFML 2.5, 2.6 ou 3.x, com os módulos de gráficos, janela e sistema. O CMake procura primeiro a SFML 3 e, se não achar, a SFML 2.5 ou 2.6.

Os comandos abaixo supõem que o terminal está na raiz do repositório, a pasta que contém `CMakeLists.txt`.

### Linux: Debian, Ubuntu e derivados

No Debian e no Ubuntu, `libsfml-dev` é a SFML 2.5 ou 2.6, conforme a versão da distribuição. O Ubuntu 22.04 traz a 2.5.1 e o Ubuntu 24.04 traz a 2.6.1. As duas servem.

```bash
sudo apt update
sudo apt install build-essential cmake libsfml-dev
cmake -S . -B build
cmake --build build
./build/elastic-collision-simulator
```

`libsfml-dev` puxa as bibliotecas compartilhadas (`libsfml-graphics`, `libsfml-window`, `libsfml-system`) e os cabeçalhos. É preciso um ambiente gráfico: o programa abre uma janela. Numa sessão só de terminal, sem display, a SFML não cria a janela.

### Linux: Fedora

O Fedora 43 ao 45 entrega a SFML 2.6 no pacote `SFML-devel`.

```bash
sudo dnf install gcc-c++ cmake SFML-devel
cmake -S . -B build
cmake --build build
./build/elastic-collision-simulator
```

### Linux: Arch Linux

O pacote `sfml` do Arch é a SFML 3.

```bash
sudo pacman -S --needed base-devel cmake sfml
cmake -S . -B build
cmake --build build
./build/elastic-collision-simulator
```

### macOS

No macOS, o compilador vem com as Command Line Tools do Xcode. Se `clang++` ainda não existir:

```bash
xcode-select --install
```

O Homebrew instala a SFML 3 com `brew install sfml`. O CMake, no Apple Silicon, não vasculha `/opt/homebrew` sozinho, então o prefixo do Homebrew entra na configuração:

```bash
brew install cmake sfml
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix)"
cmake --build build
./build/elastic-collision-simulator
```

`brew --prefix` vale tanto para Apple Silicon (`/opt/homebrew`) quanto para Intel (`/usr/local`).

A fórmula `sfml@2` (SFML 2.6.2) também funciona. Ela não é ligada no prefixo padrão do Homebrew; aponte o CMake para o prefixo dela:

```bash
brew install cmake sfml@2
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix sfml@2)"
cmake --build build
./build/elastic-collision-simulator
```

Se o CMake já tiver sido gerado com outra SFML, apague o diretório `build` antes de configurar de novo.

### O que o CMake gera

O executável se chama `elastic-collision-simulator` e fica em `build/`. Para recompilar depois de uma mudança no código, `cmake --build build` basta. Para compilar usando vários núcleos: `cmake --build build -j`.

Se a SFML estiver em outro prefixo, use `-DCMAKE_PREFIX_PATH` com o diretório que contém `lib/cmake/SFML`.

## Código

| Arquivo | Papel |
| --- | --- |
| `Colisoes/Colisoes.cpp` | `main`: cria o simulador e chama `executar` |
| `Colisoes/Simulador.cpp` | Laço do quadro: tempo, eventos, movimento, colisões, desenho |
| `Colisoes/GerenciadorGrafico.cpp` | Janela, relógio e desenho |
| `Colisoes/GerenciadorEventos.cpp` | Fechar a janela, criar e remover bolas |
| `Colisoes/GerenciadorColisoes.cpp` | Detecção e resposta dos choques |
| `Colisoes/Bola.cpp` | Círculo, integração e paredes |
| `Colisoes/ListaBolas.cpp` | Lista das bolas |
| `Colisoes/ControladorVetorial.cpp` | Módulo, normalização, produto escalar e uma rotação que o choque não usa |

`DiagramaColisoes.pdf`, na raiz, é o diagrama original do projeto.

`stdafx.h` só reúne os includes comuns (`SFML/Graphics.hpp`, `<cmath>`, o vetor e a string da biblioteca padrão). Não é um passo de pré-compilação obrigatório: o CMake compila os fontes como qualquer outro programa C++.
