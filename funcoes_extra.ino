
/**
 * @brief Realiza interpolaÃ§Ã£o linear entre dois pontos.
 * * Esta funÃ§Ã£o calcula um valor 'y' correspondente a um dado 'x' 
 * usando a fÃ³rmula da reta que passa pelos pontos (x1, y1) e (x2, y2).
 * * @param x1 Coordenada x do primeiro ponto.
 * @param x2 Coordenada x do segundo ponto.
 * @param y1 Coordenada y do primeiro ponto.
 * @param y2 Coordenada y do segundo ponto.
 * @param x Coordenada x para a qual se deseja interpolar.
 * @return O valor interpolado de y.
 */
double interpolacaoLinear (double x1, double x2, double y1, double y2, double x) {
  double a; // Coeficiente angular da reta
  double b; // Coeficiente linear da reta
  
  // Calcula o coeficiente angular (slope)
  a = (y2 - y1) / (x2 - x1);
  // Calcula o coeficiente linear (y-intercept)
  b = y1 - (a * x1);
  // Retorna o valor interpolado y = ax + b
  return (a*x + b);
}

/**
 * @brief Encontra o Ã­ndice da primeira ocorrÃªncia em uma LUT onde 'val' estÃ¡ entre LUT[i] e LUT[i+1].
 * * Esta funÃ§Ã£o Ã© usada para localizar o intervalo em uma tabela de consulta (LUT)
 * onde um determinado valor 'val' se encaixa, retornando o Ã­ndice inicial desse intervalo.
 * Garante que o Ã­ndice retornado esteja dentro dos limites vÃ¡lidos para interpolaÃ§Ã£o.
 * * @param LUT Ponteiro para a Look-Up Table (array de valores).
 * @param tam Tamanho da LUT.
 * @param val Valor a ser procurado na LUT.
 * @return O Ã­ndice 'i' tal que LUT[i] <= val < LUT[i+1], ou o Ãºltimo Ã­ndice vÃ¡lido.
 */
int encontrarIndice(double* LUT, int tam, double val) {
    int ix = 0; // Inicializa o Ã­ndice

    // Percorre a LUT para encontrar o intervalo
    for (int i = 0; i < tam - 1; i++) {
        if (val >= LUT[i] && val < LUT[i + 1]) {
            ix = i; // Encontra o Ã­ndice e sai do loop
            break;
        }
    }
    // Caso o valor seja maior ou igual ao Ãºltimo elemento da LUT,
    // o Ã­ndice Ã© ajustado para garantir que a interpolaÃ§Ã£o nÃ£o saia do range.
    // Isso Ã© importante para evitar acessar memÃ³ria invÃ¡lida (LUT[tam-1 + 1]).
    if (val >= LUT[tam - 1]) {
        ix = tam - 2; // Garante que ix+1 seja vÃ¡lido (tam-1)
    }
    return ix;
}

/**
 * @brief Calcula a potÃªncia mÃ¡xima e o State-of-Function (SOF) baseado no modelo de Shen.
 * * Esta funÃ§Ã£o estima a potÃªncia mÃ¡xima disponÃ­vel da bateria e calcula um SOF 
 * que indica a capacidade remanescente de fornecimento ou absorÃ§Ã£o de potÃªncia 
 * em relaÃ§Ã£o Ã  demanda, conforme conceitos relacionados a limites de tensÃ£o e corrente.
 * * A metodologia Ã© inspirada em modelos de estimativa de potÃªncia, como os discutidos
 * na documentaÃ§Ã£o do Simscape Battery Power Estimator, onde a potÃªncia mÃ¡xima Ã© 
 * limitada pela tensÃ£o da cÃ©lula e pela corrente mÃ¡xima permitida.
 * * @param OCV TensÃ£o de Circuito Aberto (Open Circuit Voltage) da bateria (V).
 * @param R0 ResistÃªncia interna da bateria (Ohms).
 * @param I Corrente atual da bateria (A). Positivo para carga, negativo para descarga.
 * @param Vmedida TensÃ£o medida nos terminais da bateria (V).
 * @return O valor do State-of-Function (SOF), normalizado entre 0 e 1.
 */
double calcP_max (double OCV, double R0, double I, double Vmedida) {
  double I_max_vol;    // Corrente mÃ¡xima limitada pela tensÃ£o
  double I_max;        // Corrente mÃ¡xima final (limitada por tensÃ£o ou corrente nominal)
  double P_max;        // PotÃªncia mÃ¡xima disponÃ­vel
  double P_demand;     // PotÃªncia demandada ou fornecida atualmente
  double max_p_shen;   // PotÃªncia mÃ¡xima teÃ³rica para normalizaÃ§Ã£o (baseado no modelo de Shen)
  double sof_shen_func; // State-of-Function calculado

  // Determina a corrente mÃ¡xima 'I_max' baseada na condiÃ§Ã£o de carga ou descarga
  // e nos limites de tensÃ£o (U_max/U_min) e na corrente mÃ¡xima nominal (I_max_cur).
  // Similar aos cÃ¡lculos de "Maximum Charge/Discharge Current" na documentaÃ§Ã£o do Simscape.
  if (I >= 0) { // CondiÃ§Ã£o de carga (charging)
      // I_max_vol Ã© a corrente mÃ¡xima de carga que nÃ£o excederia U_max.
      I_max_vol = (U_max - OCV) / R0; 
      // I_max Ã© o menor entre a corrente limitada por tensÃ£o e a corrente mÃ¡xima nominal.
      if(I_max_vol <= I_max_cur) {
          I_max = I_max_vol;
      } else {
          I_max = I_max_cur;
      }   
  } else { // CondiÃ§Ã£o de descarga (discharging)
      // I_max_vol Ã© a corrente mÃ¡xima de descarga que nÃ£o cairia abaixo de U_min.
      I_max_vol = (OCV - U_min) / R0;
      // I_max Ã© o menor entre a corrente limitada por tensÃ£o e a corrente mÃ¡xima nominal.
      // (considera I_max_cur como o mÃ³dulo, o sinal Ã© tratado pelo contexto da descarga)
      if(I_max_vol <= I_max_cur) {
          I_max = I_max_vol;
      } else {
          I_max = I_max_cur;
      }
  }

  // Calcula a potÃªncia mÃ¡xima (P_max) com base na corrente I_max.
  // P = V * I = (OCV +/- I*R0) * I.
  // Para carga, V = OCV + I*R0; para descarga, V = OCV - I*R0.
  // Note que para descarga, I jÃ¡ Ã© negativo, entÃ£o I_max*(OCV - (I_max * R0)) seria OCV*|I_max| - |I_max|^2*R0.
  // Se I_max for calculada como um valor positivo para descarga (mÃ³dulo da corrente),
  // entÃ£o a fÃ³rmula de potÃªncia mÃ¡xima para descarga Ã© P_max = I_max * (OCV - I_max * R0).
  if (I >= 0) { // CondiÃ§Ã£o de carga
    P_max = I_max*(OCV + (I_max * R0)); // PotÃªncia de carga mÃ¡xima
  } else { // CondiÃ§Ã£o de descarga
    P_max = I_max*(OCV - (I_max * R0)); // PotÃªncia de descarga mÃ¡xima
  }
  
  // Calcula a potÃªncia demandada/fornecida atualmente pela bateria.
  P_demand = Vmedida * I;
  
  // Calcula a potÃªncia mÃ¡xima teÃ³rica (max_p_shen) para normalizaÃ§Ã£o do SOF.
  // Esta pode ser uma potÃªncia mÃ¡xima definida pelo sistema ou um limite absoluto.
  // A referÃªncia "Simscape Battery Power Estimator" geralmente usa limites de corrente e tensÃ£o.
  if(I >= 0) { // CondiÃ§Ã£o de carga
    max_p_shen = -U_max * I_max_cur; // Pode representar a potÃªncia mÃ¡xima de carga que o sistema espera
  } else { // CondiÃ§Ã£o de descarga
    max_p_shen = U_max * I_max_cur;  // Pode representar a potÃªncia mÃ¡xima de descarga que o sistema espera
  }
  
  // Calcula o State-of-Function (SOF) usando uma relaÃ§Ã£o entre a potÃªncia disponÃ­vel,
  // a potÃªncia demandada e uma potÃªncia mÃ¡xima de referÃªncia.
  // Um SOF de 1 indica capacidade total, 0 indica limite atingido.
  // A fÃ³rmula Ã© SOF = (PotÃªncia_DisponÃ­vel - PotÃªncia_Demandada) / (PotÃªncia_MÃ¡xima_ReferÃªncia - PotÃªncia_Demandada).
  // Isso se assemelha Ã  abordagem de "State of Health (SoH) and State of Function (SoF)" 
  // que compara a capacidade atual com uma nominal ou ideal.
  sof_shen_func = (P_max - P_demand) / (max_p_shen - P_demand);
  
  // Garante que o SOF esteja dentro do intervalo [0, 1].
  if(sof_shen_func > 1) {
      sof_shen_func = 1;
  }
  
  if(sof_shen_func < 0) {
      sof_shen_func = 0;
  }

  return sof_shen_func;
}

/**
 * @brief Calcula o State-of-Function (SOF) utilizando uma abordagem simplificada (Lu).
 * * Esta funÃ§Ã£o implementa uma estimativa de SOF baseada em uma relaÃ§Ã£o entre 
 * a potÃªncia instantÃ¢nea da bateria, a potÃªncia demandada e uma potÃªncia mÃ¡xima de referÃªncia.
 * A anotaÃ§Ã£o no cÃ³digo sugere uma dÃºvida sobre a fÃ³rmula da potÃªncia 'P'.
 * * @param OCV TensÃ£o de Circuito Aberto (V).
 * @param R0 ResistÃªncia interna da bateria (Ohms).
 * @param V TensÃ£o medida nos terminais da bateria (V).
 * @param I Corrente atual da bateria (A).
 * @return O valor do SOF.
 */
double sofLu (double OCV, double R0, double V, double I) {
  double P;       // PotÃªncia instantÃ¢nea ou mÃ¡xima disponÃ­vel (a ser definida corretamente)
  double Pdemand; // PotÃªncia demandada
  double Pmax;    // PotÃªncia mÃ¡xima de referÃªncia
  double SOF;     // State-of-Function

  // CÃ¡lculo da potÃªncia 'P'. A anotaÃ§Ã£o original indica uma dÃºvida sobre a fÃ³rmula.
  // P = OCV^2 / R0 seria a potÃªncia mÃ¡xima teÃ³rica para uma carga casada,
  // mas nem sempre Ã© a potÃªncia Ãºtil mÃ¡xima.
  // P = OCV*I Ã© a potÃªncia ideal se R0 fosse zero, ou a potÃªncia gerada idealmente.
  // Para estimar SOF, 'P' deveria ser a potÃªncia mÃ¡xima real que a bateria pode fornecer/aceitar
  // sob as condiÃ§Ãµes atuais (sempre limitada por U_max/U_min e I_max_cur), similar ao P_max em 'calcP_max'.
  // Para um estimador de potÃªncia, a referÃªncia Simscape Battery Power Estimator
  // usa abordagens mais robustas para P_max, considerando os limites operacionais.
  P = pow(OCV,2)/R0; // Essa fÃ³rmula Ã© a que estÃ¡ no artigo do Caio MAS NÃO FUNCIONOU NATÃLIA #########################
  //P = OCV*I; //Essa fÃ³rmula Ã© a que estÃ¡ no artigo do Caio MAS NÃO FUNCIONOU NATÃLIA #########################
  
  // PotÃªncia demandada/fornecida atualmente.
  Pdemand = V*I;

  // PotÃªncia mÃ¡xima de referÃªncia para normalizaÃ§Ã£o do SOF.
  // Esta parece ser uma potÃªncia mÃ¡xima de carga ou descarga absoluta do sistema.
  Pmax = -U_max * I_max_cur; // O sinal indica se Ã© para carga ou descarga mÃ¡xima.
  
  // CÃ¡lculo do SOF.
  // A interpretaÃ§Ã£o deste SOF depende fortemente da definiÃ§Ã£o de P e Pmax.
  // Se P for a potÃªncia disponÃ­vel e Pmax uma potÃªncia de referÃªncia,
  // o SOF indica a margem de operaÃ§Ã£o em relaÃ§Ã£o Ã  demanda e ao limite.
  SOF = (P - Pdemand)/(Pmax - Pdemand);

  return SOF;
}

/**
 * @brief Calcula o State-of-Function (SOF) utilizando o modelo de Plett (ou similar a ele).
 * * Esta funÃ§Ã£o implementa uma estimativa mais detalhada do SOF, considerando 
 * limites de tensÃ£o, corrente e SOC, inspirada em abordagens como as de Gregory L. Plett, 
 * que sÃ£o frequentemente usadas em sistemas de gerenciamento de bateria (BMS).
 * A metodologia Ã© semelhante Ã  "Maximum Power (Pmax) Estimation" e 
 * "State of Function (SoF)" detalhadas na documentaÃ§Ã£o do Simscape Battery Power Estimator,
 * que leva em conta as restriÃ§Ãµes operacionais da bateria.
 * * @param OCV TensÃ£o de Circuito Aberto (V).
 * @param R0 ResistÃªncia interna da bateria (Ohms).
 * @param V TensÃ£o medida nos terminais da bateria (V).
 * @param I Corrente atual da bateria (A).
 * @param SOC Estado de Carga (State of Charge) da bateria (0-1).
 * @param T_medido Temperatura medida da bateria (Â°C).
 * @return O valor do SOF, normalizado entre 0 e 1.
 */
double sofPlett (double OCV, double R0, double V, double I, double SOC, double T_medido) {
  // ParÃ¢metros estÃ¡ticos da bateria e do sistema.
  double SOCmin = 0.0;     // SOC mÃ­nimo permitido
  double SOCmax = 0.97;    // SOC mÃ¡ximo permitido (para evitar sobrecarga/descarga total)
  double miSOC = 0.95;     // Fator de eficiÃªncia do SOC (pode ser usado para perdas de Coulomb)
  double T_amos = 1;//0.001; // Tempo de amostragem (segundos), influencia o cÃ¡lculo do SOC futuro
  double I_max_cur_p = I_max_cur; // Corrente mÃ¡xima permitida (carga)
  double I_min_cur_p = -I_max_cur; // Corrente mÃ­nima permitida (descarga)
    
  double Np = 1.0; // NÃºmero de cÃ©lulas em paralelo (para escalabilidade do pack)
  double Ns = 1.0; // NÃºmero de cÃ©lulas em sÃ©rie (para escalabilidade do pack)
  // PotÃªncias especÃ­ficas por cÃ©lula (W/cÃ©lula), multiplicadas por Ns para o pack.
  // Estes valores seriam obtidos de caracterizaÃ§Ã£o ou especificaÃ§Ãµes.
  double P_max_espec = 64.3*Ns;  
  double P_min_espec = 3.35*(-64.3)*Ns; 
        
  // ##################### Este cÃ³digo funciona apenas para UMA cÃ©lula no momento #####################
  // A escalabilidade Np e Ns Ã© implementada apenas no cÃ¡lculo final da potÃªncia P.
  // As lÃ³gicas de Ivolt e Isoc deveriam ser adaptadas para um pack multicÃ©lula.
    
  // VariÃ¡veis locais para cÃ¡lculos intermediÃ¡rios.
  double Ivolt; // Corrente limitada por tensÃ£o
  double Isoc;  // Corrente limitada por SOC
  double Icalc; // Corrente mÃ¡xima/mÃ­nima calculada para potÃªncia
  double P;     // PotÃªncia mÃ¡xima disponÃ­vel calculada

  // CÃ¡lculo da corrente limitada por tensÃ£o (Ivolt).
  // Similar Ã  lÃ³gica em 'calcP_max' e aos limites de tensÃ£o em Simscape.
  if (I > 0) { // CondiÃ§Ã£o de carga
      Ivolt = -(OCV - U_max) / R0; // Corrente mÃ¡xima de carga para nÃ£o exceder U_max
  } else { // CondiÃ§Ã£o de descarga
      Ivolt = -(OCV - U_min) / R0; // Corrente mÃ¡xima de descarga para nÃ£o cair abaixo de U_min
  }

  // CÃ¡lculo do SOC futuro (b), usado para determinar os limites de corrente por SOC.
  // A equaÃ§Ã£o b = SOC - ((miSOC*T_amos*I)/(3600*BatteryCapacity)) projeta o SOC apÃ³s
  // um tempo T_amos sob a corrente I.
  double b = SOC-((miSOC*T_amos*I)/(3600*BatteryCapacity));
  
  // CÃ¡lculo da corrente limitada por SOC (Isoc).
  // Isso garante que a corrente nÃ£o leve o SOC para fora dos limites SOCmin/SOCmax.
  // A lÃ³gica Ã© inversa: dada a restriÃ§Ã£o de SOC, qual a corrente mÃ¡xima/mÃ­nima permitida?
  if (I > 0) { // CondiÃ§Ã£o de carga
      Isoc = -(3600* BatteryCapacity * (b - SOCmax)) / (miSOC * T_amos); // Corrente de carga para nÃ£o exceder SOCmax
  } else { // CondiÃ§Ã£o de descarga
      Isoc = -(3600* BatteryCapacity * (b - SOCmin)) / (T_amos); // Corrente de descarga para nÃ£o cair abaixo de SOCmin
  }
    
  // Determina a corrente 'Icalc' que Ã© o valor mais restritivo entre
  // a corrente nominal (I_max_cur_p/I_min_cur_p), a corrente limitada por tensÃ£o (Ivolt)
  // e a corrente limitada por SOC (Isoc).
  // Isso Ã© crucial para estimar a potÃªncia mÃ¡xima real que a bateria pode fornecer/aceitar.
  if (I > 0) { // CondiÃ§Ã£o de carga
      Icalc = fmin(I_max_cur_p, Ivolt); // Menor entre corrente nominal e limite de tensÃ£o
      Icalc = fmin(Icalc, Isoc);       // Menor entre o resultado anterior e o limite de SOC
  } else { // CondiÃ§Ã£o de descarga
      Icalc = fmax(I_min_cur_p, Ivolt); // Maior (menos negativa) entre corrente nominal e limite de tensÃ£o
      Icalc = fmax(Icalc, Isoc);       // Maior (menos negativa) entre o resultado anterior e o limite de SOC
  }
    
  // Calcula a potÃªncia mÃ¡xima (P) que a bateria pode fornecer ou absorver,
  // considerando a corrente 'Icalc' e os parÃ¢metros do modelo.
  // TambÃ©m considera limites de potÃªncia especÃ­ficos do pack (P_max_espec, P_min_espec).
  if (I > 0) { // CondiÃ§Ã£o de carga
    double aux1;
    double aux2;
    double V0;      // TensÃ£o de circuito aberto para o SOC futuro
    double soc_aux; // SOC projetado apÃ³s a corrente Icalc por T_amos
        
    aux1 = Ns * P_max_espec; // PotÃªncia mÃ¡xima de carga especÃ­fica para o nÃºmero de cÃ©lulas em sÃ©rie
    soc_aux = SOC - ((Icalc*miSOC*T_amos)/(3600*BatteryCapacity)); // SOC projetado
    V0 = calcularOCV(T_medido, soc_aux); // OCV para o SOC projetado
    aux2 = Icalc*(V0 - (Icalc*R0)); // PotÃªncia calculada pela equaÃ§Ã£o da bateria (V*I)
    P = fmin(aux1,aux2); // A potÃªncia mÃ¡xima de carga Ã© o menor entre o limite especÃ­fico e o calculado
    P = Np*P; // Escala a potÃªncia para o nÃºmero de cÃ©lulas em paralelo
  } else { // CondiÃ§Ã£o de descarga
    double aux1;
    double aux2;
    double V0;
    double soc_aux;
        
    aux1 = Ns * P_min_espec; // PotÃªncia mÃ­nima de descarga especÃ­fica para o nÃºmero de cÃ©lulas em sÃ©rie
    soc_aux = SOC - ((Icalc*T_amos)/(3600*BatteryCapacity)); // SOC projetado
    V0 = calcularOCV(T_medido, soc_aux); // OCV para o SOC projetado
    aux2 = Icalc*(V0 - (Icalc*R0)); // PotÃªncia calculada pela equaÃ§Ã£o da bateria (V*I)
    P = fmax(aux1,aux2); // A potÃªncia mÃ¡xima de descarga Ã© o maior (menos negativa) entre o limite especÃ­fico e o calculado
    P = Np*P; // Escala a potÃªncia para o nÃºmero de cÃ©lulas em paralelo
  }
    
  // PotÃªncia demandada ou fornecida atualmente.
  double P_demand = V * I;
    
  // PotÃªncia mÃ¡xima de referÃªncia para normalizaÃ§Ã£o do SOF.
  // Esta pode ser uma potÃªncia mÃ¡xima teÃ³rica ou nominal do sistema.
  double max_p_plett;
  if(I > 0) { // CondiÃ§Ã£o de carga
      max_p_plett = U_max * I_max_cur * 2; // Exemplo de um limite de potÃªncia de carga de referÃªncia
  } else { // Condicao de descarga
      max_p_plett = -U_max * I_max_cur * 2; // Exemplo de um limite de potÃªncia de desca
    rga de referÃªncia
  }
    
  // Calcula o State-of-Function (SOF) usando a mesma lÃ³gica de normalizaÃ§Ã£o.
  // O SOF indica quÃ£o prÃ³ximo a bateria estÃ¡ de seus limites operacionais,
  // considerando a potÃªncia disponÃ­vel e a demandada.
  double sof_plett_func = (P - P_demand) / (max_p_plett - P_demand);
  
  // Garante que o SOF esteja dentro do intervalo [0, 1].
  if(sof_plett_func > 1) {
      sof_plett_func = 1;
  }
    
  if(sof_plett_func < 0) {
      sof_plett_func = 0;
  }
  return sof_plett_func;
}

/**
 * @brief Calcula a TensÃ£o de Circuito Aberto (OCV) usando interpolaÃ§Ã£o bilinear em LUTs.
 * * Esta funÃ§Ã£o utiliza as tabelas de consulta (LUTs) de temperatura e SOC para
 * realizar uma interpolaÃ§Ã£o bilinear e determinar o valor da OCV correspondente
 * Ã  temperatura e SOC medidos/estimados. Ã um mÃ©todo comum para obter
 * caracterÃ­sticas nÃ£o lineares de baterias.
 * * @param tempMedido Temperatura atual da bateria (Â°C).
 * @param SOCEstimado Estado de Carga estimado da bateria (0-1).
 * @return O valor da OCV interpolado.
 */
double calcularOCV(double tempMedido, double SOCEstimado) {
    // Calcula o tamanho das LUTs de temperatura e SOC
    int tamTemp = sizeof(tempLUT) / sizeof(tempLUT[0]);
    int tamSOC = sizeof(socLUT) / sizeof(socLUT[0]);

    // Encontra os Ã­ndices dos intervalos nas LUTs correspondentes
    int ixTemp = encontrarIndice(tempLUT, tamTemp, tempMedido);
    int ixSOC = encontrarIndice(socLUT, tamSOC, SOCEstimado);

    // ObtÃ©m os valores de x (temperatura e SOC) para os pontos de interpolaÃ§Ã£o
    double xTemp1 = tempLUT[ixTemp];
    double xTemp2 = tempLUT[ixTemp + 1];
    double xSOC1 = socLUT[ixSOC];
    double xSOC2 = socLUT[ixSOC + 1];

    // Realiza interpolaÃ§Ã£o linear ao longo da dimensÃ£o da temperatura para dois SOCs adjacentes
    // Para OCVLUT[ixSOC][temp], interpola entre tempLUT[ixTemp] e tempLUT[ixTemp+1]
    double yTemp1 = OCVLUT[ixSOC][ixTemp];
    double yTemp2 = OCVLUT[ixSOC][ixTemp + 1];
    double y1 = interpolacaoLinear(xTemp1, xTemp2, yTemp1, yTemp2, tempMedido);

    // Para OCVLUT[ixSOC+1][temp], interpola entre tempLUT[ixTemp] e tempLUT[ixTemp+1]
    yTemp1 = OCVLUT[ixSOC + 1][ixTemp];
    yTemp2 = OCVLUT[ixSOC + 1][ixTemp + 1];
    double y2 = interpolacaoLinear(xTemp1, xTemp2, yTemp1, yTemp2, tempMedido);

    // Realiza interpolaÃ§Ã£o linear final ao longo da dimensÃ£o do SOC, usando os resultados das interpolaÃ§Ãµes anteriores
    return interpolacaoLinear(xSOC1, xSOC2, y1, y2, SOCEstimado);
}

/**
 * @brief Calcula a ResistÃªncia Interna (R0) usando interpolaÃ§Ã£o bilinear em LUTs.
 * * Similar Ã  funÃ§Ã£o `calcularOCV`, esta funÃ§Ã£o utiliza as tabelas de consulta (LUTs) 
 * de temperatura e SOC para interpolar e determinar o valor da resistÃªncia interna ($R_0$) 
 * correspondente Ã  temperatura e SOC medidos/estimados. A resistÃªncia interna Ã© 
 * um parÃ¢metro crucial para a estimativa de potÃªncia da bateria.
 * * @param tempMedido Temperatura atual da bateria (Â°C).
 * @param SOCEstimado Estado de Carga estimado da bateria (0-1).
 * @return O valor da R0 interpolado.
 */
double calcularR0 (double tempMedido, double SOCEstimado) {
    int ixTemp = 0;
    int ixSOC = 0;

    int tamTemp = sizeof(tempLUT)/sizeof(tempLUT[0]);
    int tamSOC = sizeof(socLUT)/sizeof(socLUT[0]);

    // Procurar Ã­ndice de temperatura
    // A lÃ³gica Ã© similar a 'encontrarIndice', mas com tratamento explÃ­cito para extremos.
    for (int i = 0; i < tamTemp - 1; i++) {
        if (tempMedido >= tempLUT[i] && tempMedido <= tempLUT[i+1]) {
            ixTemp = i;
            break;
        }
    }
    // Tratamento para valores fora do limite inferior da LUT
    if (tempMedido <= tempLUT[0]) {
        ixTemp = 0;
    } 
    // Tratamento para valores fora do limite superior da LUT
    else if (tempMedido >= tempLUT[tamTemp-1]) {
        ixTemp = tamTemp - 2; // Para nÃ£o estourar tempLUT[ixTemp+1]
    }

    // Procurar Ã­ndice de SOC
    // A lÃ³gica Ã© similar a 'encontrarIndice', mas com tratamento explÃ­cito para extremos.
    for (int i = 0; i < tamSOC - 1; i++) {
        if (SOCEstimado >= socLUT[i] && SOCEstimado <= socLUT[i+1]) {
            ixSOC = i;
            break;
        }
    }
    // Tratamento para valores fora do limite inferior da LUT
    if (SOCEstimado <= socLUT[0]) {
        ixSOC = 0;
    } 
    // Tratamento para valores fora do limite superior da LUT
    else if (SOCEstimado >= socLUT[tamSOC-1]) {
        ixSOC = tamSOC - 2;
    }

    // ObtÃ©m os valores de x (temperatura e SOC) para os pontos de interpolaÃ§Ã£o
    double xTemp1 = tempLUT[ixTemp];
    double xTemp2 = tempLUT[ixTemp + 1];
    double xSOC1 = socLUT[ixSOC];
    double xSOC2 = socLUT[ixSOC + 1];

    // Realiza interpolaÃ§Ã£o linear ao longo da dimensÃ£o da temperatura para dois SOCs adjacentes
    // Para R0LUT[ixSOC][temp], interpola entre tempLUT[ixTemp] e tempLUT[ixTemp+1]
    double yTemp1 = R0LUT[ixSOC][ixTemp];
    double yTemp2 = R0LUT[ixSOC][ixTemp + 1];
    double y1 = interpolacaoLinear(xTemp1, xTemp2, yTemp1, yTemp2, tempMedido);

    // Para R0LUT[ixSOC+1][temp], interpola entre tempLUT[ixTemp] e tempLUT[ixTemp+1]
    yTemp1 = R0LUT[ixSOC + 1][ixTemp];
    yTemp2 = R0LUT[ixSOC + 1][ixTemp + 1];
    double y2 = interpolacaoLinear(xTemp1, xTemp2, yTemp1, yTemp2, tempMedido);

    // Realiza interpolaÃ§Ã£o linear final ao longo da dimensÃ£o do SOC, usando os resultados das interpolaÃ§Ãµes anteriores
    return interpolacaoLinear(xSOC1, xSOC2, y1, y2, SOCEstimado);
}