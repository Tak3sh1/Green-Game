int pinoVermelho = 9;
int pinoVerde = 10;
int pinoAzul = 11;

int pinoBotao = 2;
int estadoBotaoAnterior = HIGH;
int modoAtual = 0;
const int totalModos = 7; 

unsigned long tempoInicio;
bool jogoAtivo = false;
int pontuacao = 0;
int corAlvo = 1; 

void setup() {
  pinMode(pinoVermelho, OUTPUT);
  pinMode(pinoVerde, OUTPUT);
  pinMode(pinoAzul, OUTPUT);
  
  pinMode(pinoBotao, INPUT_PULLUP); 
  
  Serial.begin(9600);
  Serial.println("=== JOGO DO REFLEXO ===");
  Serial.println("Pressione o botao QUANDO a luz ficar VERDE!");
  Serial.println("Cada acerto: +10 pontos");
  Serial.println("Pressione para comecar...");
}

void loop() {
  int estadoBotao = digitalRead(pinoBotao);

  if (estadoBotao == LOW && estadoBotaoAnterior == HIGH) {
    
    if (!jogoAtivo) {
      jogoAtivo = true;
      pontuacao = 0;
      modoAtual = 0;
      tempoInicio = millis();
      Serial.println("JOGO INICIADO! Acerte o VERDE!");
      mostrarCorSolida(modoAtual);
    } else {
      verificarAcerto();
    }
    
    delay(300); 
  }

  if (jogoAtivo) {
    unsigned long tempoAtual = millis();

    if (tempoAtual - tempoInicio > 2000) {
      modoAtual++;
      if (modoAtual >= totalModos) {
        modoAtual = 0;
      }

      if (modoAtual == corAlvo) {
        mostrarCorSolida(modoAtual);
      } else {
        mudarCor(modoAtual);
      }
      
      tempoInicio = tempoAtual;
    }
  }

  estadoBotaoAnterior = estadoBotao;
}

void verificarAcerto() {
  if (modoAtual == corAlvo) {
    pontuacao += 10;
    Serial.print("*** ACERTOU! *** Pontuacao: ");
    Serial.println(pontuacao);

    for(int i = 0; i < 3; i++) {
      analogWrite(pinoVerde, 0);
      delay(150);
      analogWrite(pinoVerde, 255);
      delay(150);
    }
  } else {
    Serial.print("Errou! Cor atual: ");
    Serial.print(modoAtual);
    Serial.print(" - Pontuacao: ");
    Serial.println(pontuacao);
  }
}

void mostrarCorSolida(int modo) {
  int r = 0, g = 0, b = 0;

  switch (modo) {
    case 0: r = 255; g = 0;   b = 0;   break; // Vermelho
    case 1: r = 0;   g = 255; b = 0;   break; // Verde - COR ALVO!
    case 2: r = 0;   g = 0;   b = 255; break; // Azul
    case 3: r = 255; g = 255; b = 0;   break; // Amarelo
    case 4: r = 0;   g = 255; b = 255; break; // Ciano
    case 5: r = 255; g = 0;   b = 255; break; // Magenta
    case 6: r = 255; g = 255; b = 255; break; // Branco
  }

  analogWrite(pinoVermelho, r);
  analogWrite(pinoVerde, g);
  analogWrite(pinoAzul, b);
}

void mudarCor(int modo) {
  int r = 0, g = 0, b = 0;

  switch (modo) {
    case 0: r = 255; g = 0;   b = 0;   break; // Vermelho
    case 1: r = 0;   g = 255; b = 0;   break; // Verde
    case 2: r = 0;   g = 0;   b = 255; break; // Azul
    case 3: r = 255; g = 255; b = 0;   break; // Amarelo
    case 4: r = 0;   g = 255; b = 255; break; // Ciano
    case 5: r = 255; g = 0;   b = 255; break; // Magenta
    case 6: r = 255; g = 255; b = 255; break; // Branco
  }

  transicaoSuave(r, g, b);
}

void transicaoSuave(int rFinal, int gFinal, int bFinal) {
  static int rAtual = 0, gAtual = 0, bAtual = 0;

  for (int i = 0; i <= 255; i++) {
    rAtual = ajustarValor(rAtual, rFinal);
    gAtual = ajustarValor(gAtual, gFinal);
    bAtual = ajustarValor(bAtual, bFinal);

    analogWrite(pinoVermelho, rAtual);
    analogWrite(pinoVerde, gAtual);
    analogWrite(pinoAzul, bAtual);

    delay(5); 
  }
}

int ajustarValor(int atual, int alvo) {
  if (atual < alvo) return atual + 1;
  else if (atual > alvo) return atual - 1;
  else return atual;
}