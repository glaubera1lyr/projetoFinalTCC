
/*
 *
 * CÃ³digo de CÃ¡lculo de SoF
 * 21/07/2025
 * GlÃ¡uber Leal Silva
 *
 */

// Define o tamanho mÃ¡ximo da fila de mensagens para 5 itens.
// 'static const' garante que esta variÃ¡vel sÃ³ Ã© visÃ­vel neste arquivo e seu valor nÃ£o pode ser alterado.
// Isso Ã© uma boa prÃ¡tica para constantes em C/C++.
static const uint8_t msg_queue_len = 5;


// --- VariÃ¡veis de Teste (Apagar depois) ---
// Estas variÃ¡veis sÃ£o para simulaÃ§Ã£o e devem ser removidas em um cÃ³digo de produÃ§Ã£o.
#define bot 18 // Define o pino 18 como 'bot' (provavelmente um botÃ£o).
int jv = 0; // Contador de iteraÃ§Ãµes, usado para controlar o acesso aos arrays de dados.
int amostras = 200; // NÃºmero total de amostras nos arrays de teste.
bool press = false; // Flag booleana, provavelmente para indicar se um botÃ£o foi pressionado.
double dados[200]; // Array para armazenar dados processados (provavelmente resultados do SoF).

// Arrays de dados de teste: corrente, estado de carga (SoC), temperatura e tensÃ£o.
// Em um sistema real, estes dados viriam de sensores.
double corr[200] = {
    -2.619733233299089, -1.724442198851791, -4.739438133990382, -1.331533831704862, -0.784986355475671,
    -3.056897043450705, -2.043301979044617, -0.045845248660252, -5.437444167744207, -2.014853893520806,
    -0.013614338863830, -2.566530359591304, -2.576635131434217, -3.131642066075019, -2.011675896213039,
    -3.586152198056267, -3.318130239345078, -0.331818985998514, -0.982556842907584, -1.504874220280098,
    -1.681417850452705, -1.511434195359052, -0.542722755656453, -1.039959540502842, -1.452279805900357,
    -0.710002078012372, -1.345635028237478, -1.602022310541317, -1.532338216400716, -1.678031905960600,
    -1.450553722773981, -0.413313643105723, -1.600129271101215, -1.263589165835242, -2.428915130291633,
    -0.925499954652455, -2.190632731100496, -1.340239011934824, -0.247782791318239, -0.046742614498191,
    -1.932498621664821, -2.278390587486566, -2.396175998203571, -0.974856793349249, -1.424740397950191,
    -0.476056427958792, -1.571760827056293, -2.008682784897725, -0.349372312971391, -2.087998325835332,
    -4.277532421613442, -3.407569499837601, -0.537177407977479, -1.673419710444884, -3.085803099129071,
    -1.087966651979985, -2.999890974935198, -0.766422323570097, -2.320488679551873, -4.363531134347954,
    -0.303636516151478, -0.049992547112318, -3.204014850934991, -6.109141230293202, -3.102470154919753,
    -5.233001448942543, -2.553099959334781, -3.692167211919729, -2.478433455830585, -3.205056267804217,
    -0.555254651365224, -1.087135580224783, -5.003306757675440, -4.021178658261476, -0.061776462757125,
    -1.048884053382138, -7.554227770463219, -2.965848763147981, -0.734355302752663, -1.456019820588545,
    -4.506066445512116, -0.858940766223536, -1.995820111382062, -1.006178119181687, -2.533574221574122,
    -1.815988192202780, -3.843172756603165, -4.734904840199435, -0.394778339972094, -2.382367455142347,
    -0.975532176511367, -0.184131031459470, -0.247682808360041, -1.822130255400178, -2.219092493197543,
    -6.933773076118163, -2.116571037133419, -0.306774503770999, -2.390726969454914, -1.677817706484173,
    -1.565300842498689, -1.617769729907479, -1.126002020294944, -0.100347975858333, -4.148116376704164,
    -0.088038238117561, -1.426091743814968, -1.639104620860223, -3.233253449436009, -0.911892754574217,
    -0.319203668804460, -0.916569025933494, -0.480791935094588, -2.851942953774977, -1.472514072139644,
    -0.540899158315682, -0.123129765090097, -3.572968191737858, -3.655150027941212, -0.471651874035586,
    -2.489566220984775, -1.653403516104127, -3.504253406593533, -6.205157585577133, -2.722421440849584,
    -1.030430632829296, -2.388294762094890, -3.147568220039827, -4.339605814793961, -4.830753685312300,
    -0.727003553665252, -1.969031935805666, -0.073270285603357, -0.253516633622770, -0.958347872349500,
    -2.723876400455830, -2.245845761149495, -3.013585875018051, -2.793264507048979, -4.106748129352871,
    -3.482943321208096, -2.949101457705229, -2.460664454211865, -1.962239770015891, -0.017070227805526,
    -0.497852683444817, -1.843954795037092, -1.304110465756679, -0.234506368499408, -3.084433855088567,
    -2.135985472749547, -1.598640529315614, -1.308795215645456, -0.573542943590016, -3.746485873922285,
    -0.570980570378264, -2.465249131365080, -1.187770570434357, -0.471051054381749, -1.793909793650215,
    -0.737018697491582, -4.172190083020989, -2.786182067222546, -2.277889170887697, -0.453148840347694,
    -0.978969954936166, -0.647604208418809, -0.698801474609646, -7.249296749962672, -1.890290245804142,
    -0.705711067091459, -4.908936991752088, -7.505787340604325, -2.773203980913042, -2.739223294011189,
    -2.251358749350889, -2.151540314604814, -1.751406312465537, -3.888692839259539, -1.597641638397013,
    -0.100990086480652, -3.071622374397953, -0.921161484436085, -0.341182766691005, -2.001441664592880,
    -3.020835686241943, -4.534876548035677, -0.392228633181453, -0.986112254258529, -3.368980350110969,
    -0.083395993950993, -0.000000000000000, -0.000000000000000, -0.000000000000000, -0.000000000000000,
    -0.000000000000000, -0.000000000000000, -0.000000000000000, -0.000000000000000, -0.000000000000000
};

double socm[200] = {
    0.961081008648096, 0.960561220308141, 0.960219069078210, 0.959278704369085, 0.959014511148512,
    0.958858759887490, 0.958252232696344, 0.957846815637013, 0.957837719357526, 0.956758861387739,
    0.956359088789803, 0.956356387532107, 0.955847155317887, 0.955335918188646, 0.954714560635841,
    0.954315418592930, 0.953603880458398, 0.952945521283916, 0.952879684183516, 0.952684732428968,
    0.952386146274152, 0.952052531621285, 0.951752643884114, 0.951644960797687, 0.951438619619016,
    0.951150468863862, 0.951009595435681, 0.950742604358654, 0.950424742789114, 0.950120707428705,
    0.949787764590233, 0.949499956311902, 0.949417949636670, 0.949100463670181, 0.948849751534103,
    0.948367823928901, 0.948184192985531, 0.947749543634125, 0.947483623195261, 0.947434459943019,
    0.947425185614745, 0.947041753348554, 0.946589691724067, 0.946114259978405, 0.945920836011467,
    0.945638149424584, 0.945543693784101, 0.945231836477145, 0.944833288305553, 0.944763968402189,
    0.944349683020079, 0.943500966269762, 0.942824861210270, 0.942718278391215, 0.942386250670888,
    0.941773988151223, 0.941558121752032, 0.940962905288739, 0.940810837367395, 0.940350422946850,
    0.939484642959864, 0.939424397619373, 0.939414478463211, 0.938778761230868, 0.937566630034385,
    0.936951060559203, 0.935912766620921, 0.935406199168664, 0.934673626309159, 0.934181873639353,
    0.933545949776696, 0.933435780203009, 0.933220078698998, 0.932227359104209, 0.931429506195815,
    0.931417248961156, 0.931209137045804, 0.929710282329457, 0.929121820273262, 0.928976114856052,
    0.928687222034510, 0.927793161231821, 0.927622736476605, 0.927226740422758, 0.927027101907047,
    0.926524408609116, 0.926164093491628, 0.925401559214539, 0.924462093968476, 0.924383764932755,
    0.923911072977381, 0.923717515005854, 0.923680981071052, 0.923631837656695, 0.923270303875874,
    0.922830007746287, 0.921454259120073, 0.921034304549226, 0.920973436592115, 0.920499086002938,
    0.920166185664347, 0.919855610100372, 0.919534624042854, 0.919311210943604, 0.919291300630937,
    0.918468261667293, 0.918450793762893, 0.918167839051822, 0.917842619881017, 0.917201101339449,
    0.917020170237340, 0.916956836176065, 0.916774977242352, 0.916679582017138, 0.916113720319972,
    0.915821554829484, 0.915714233567913, 0.915689803058954, 0.914980880798692, 0.914255652618536,
    0.914162070897512, 0.913668109345718, 0.913340053092524, 0.912644764718203, 0.911413582657587,
    0.910873419673295, 0.910668969150920, 0.910195101142568, 0.909570583638592, 0.908709550738816,
    0.907751067864734, 0.907606821127899, 0.907216140188259, 0.907201602433178, 0.907151301513805,
    0.906961153126447, 0.906420701459702, 0.905975097142013, 0.905377163436641, 0.904822944288402,
    0.904008113310357, 0.903317053127565, 0.902731913949445, 0.902243686875209, 0.901854353587510,
    0.901850966637552, 0.901752186343215, 0.901386322296592, 0.901127570220038, 0.901081041178669,
    0.900469050334409, 0.900045243692987, 0.899728053111777, 0.899468371521357, 0.899354573318251,
    0.898611222946453, 0.898497933150758, 0.898008796418353, 0.897773127654363, 0.897679665143576,
    0.897323730660700, 0.897177496792162, 0.896349681299511, 0.895796867397293, 0.895344905260208,
    0.895254994775998, 0.895060754705571, 0.894932261807062, 0.894793610720827, 0.893355258191069,
    0.892980200602614, 0.892840178565505, 0.891866183130618, 0.890376939610654, 0.889826700725552,
    0.889283204040233, 0.888836505875679, 0.888409612956114, 0.888062111703649, 0.887290545664114,
    0.886973553275554, 0.886953515559986, 0.886344066676165, 0.886161296540373, 0.886093601546981,
    0.885696490105593, 0.885097117945628, 0.884197340852778, 0.884119517711278, 0.883923860517960,
    0.883255412035795, 0.883238865211587, 0.883238865211587, 0.883238865211587, 0.883238865211587,
    0.883238865211587, 0.883238865211587, 0.883238865211587, 0.883238865211587, 0.883238865211587
};

double tempp[200] = {
    326.954510573853042, 326.942419781167530, 326.645213375884055, 327.897376731462884, 327.074290993891680,
    326.542183761231740, 326.871795277710078, 326.681314733739271, 326.283949417601264, 328.113763626892137,
    327.341733528887289, 326.643878752250032, 326.708441515149104, 326.742342665044532, 326.964620506713175,
    326.702598133902086, 327.125015880633043, 327.225282950889209, 326.587320679232278, 326.293255426497296,
    326.213806528469945, 326.204381170016291, 326.164536092777723, 326.020119641828103, 325.989408296723070,
    326.034710213400444, 325.961748286994634, 326.000428605219952, 326.065909772251757, 326.087527313601299,
    326.126115589771416, 326.105172205933798, 325.979761001418581, 326.052356685399388, 326.035114312521216,
    326.279807045671930, 326.115488831650339, 326.258861433358959, 326.159657246076165, 326.003021471560430,
    325.914122052718994, 326.086385958294727, 326.266602298417581, 326.397630308276462, 326.185422608797694,
    326.133700197327471, 325.998669344243353, 326.058052192481966, 326.183260015590520, 326.019500080833893,
    326.181660513033194, 327.097919066909242, 327.201090094584572, 326.584345251078389, 326.397497611610277,
    326.695778932591566, 326.362168565144430, 326.645935993457385, 326.299522872768478, 326.396700861538477,
    327.264833742296560, 326.607444385234317, 326.243676839317573, 326.658392540203465, 328.503188533346929,
    327.853323526860663, 328.563853199013010, 327.701150558991230, 327.658119618792739, 327.185354700298149,
    327.176104593167850, 326.572105196041775, 326.295349290982472, 327.580274676173019, 327.748330025943005,
    326.865774910186701, 326.450706071794855, 329.602758754499689, 328.408194385425190, 327.257911491968912,
    326.726376089987298, 327.537244121088122, 326.795137973474368, 326.587164561646603, 326.293822257523288,
    326.461702599388161, 326.364106009450666, 327.007394564304434, 327.823834451304037, 326.916185355023686,
    326.757036280239845, 326.382985953503521, 326.123214655626725, 325.983255929906136, 326.105307563248857,
    326.269640660110554, 328.990462422591236, 327.816161877999036, 326.908272078435061, 326.756565143262605,
    326.496814037835122, 326.332959702126857, 326.253892936113914, 326.128313000605999, 325.982918459627456,
    326.956121825411685, 326.434103074886139, 326.273569400542328, 326.226091274230498, 326.676434108561068,
    326.332138288587657, 326.099678814976812, 326.018227402134187, 325.936466201635710, 326.376954941721010,
    326.251021502141214, 326.067175147375508, 325.949901146347031, 326.669620366510287, 327.099219882745956,
    326.525335911476191, 326.580314111566338, 326.397108472801278, 326.885641996804452, 328.770932393965495,
    327.880832562411058, 327.003392241351321, 326.811985615887011, 326.967849799787189, 327.605912382323481,
    328.234178729950543, 327.163208238534423, 326.787041721961543, 326.341778187331329, 326.102672865914087,
    326.025319701442925, 326.386798827022346, 326.436561243727567, 326.714881034321706, 326.787421816988513,
    327.391564967818397, 327.426871568259855, 327.232578281032374, 326.962125887514958, 326.677254210145463,
    326.281606517087141, 326.081355162735804, 326.169067553073489, 326.110782095527327, 325.976181110807374,
    326.494122597961450, 326.467138927786948, 326.326902300347683, 326.197674287963423, 326.040679335903917,
    326.811109275327397, 326.374912833195140, 326.495809582732477, 326.270601844301211, 326.073706088714346,
    326.152979532041002, 326.029570666259474, 327.011231859237000, 326.945948844421878, 326.750151520471718,
    326.334072282902753, 326.153927685867416, 326.022273256790754, 325.954761504706539, 329.140496414583538,
    327.845388459264882, 326.949226464956041, 327.916839883217449, 330.425782730375829, 328.797940724727312,
    327.898459990554727, 327.258300903296572, 326.882098063684282, 326.581141215959349, 327.154375205220560,
    326.697732094006653, 326.293376200872899, 326.648458381108810, 326.317670997425751, 326.092643680763729,
    326.207142915405882, 326.581265628300741, 327.480455213790776, 326.728850230906517, 326.368817097122871,
    326.802639755349333, 326.350371305659451, 326.103369940692176, 325.968703418597613, 325.895282479504488,
    325.855252973926895, 325.833428664178712, 325.821529928753989, 325.815042671824358, 325.811505783154303
};

double tens[200] = {
    3.162066130180395, 3.236127486333025, 2.987482647270558, 3.265806599974571, 3.309142671259759,
    3.126626925910022, 3.207170560928009, 3.363550746470492, 2.940277050023142, 3.207708568137880,
    3.359638190736731, 3.165240513355629, 3.164341714288097, 3.122852936920559, 3.205596072611989,
    3.090362393115637, 3.110558622123648, 3.322351957417466, 3.276149812684169, 3.238885708651281,
    3.225973199165917, 3.237192740174691, 3.303275153599392, 3.268764754884623, 3.240038046852991,
    3.289822079772288, 3.246375015411815, 3.228551729598345, 3.232626680935363, 3.222395952237223,
    3.237185505113083, 3.305680846742948, 3.227252578933706, 3.249453757436961, 3.172366144425819,
    3.271737475518414, 3.187994436914380, 3.244219804302995, 3.316548032660222, 3.329863444212465,
    3.204947354626683, 3.181958164505412, 3.174057434620481, 3.268260250372150, 3.238385893994117,
    3.301329565833045, 3.228575265101160, 3.199510325546504, 3.309705213592477, 3.194155849822514,
    3.048492550432260, 3.106090545825511, 3.297108076452321, 3.221399763509836, 3.127211549090322,
    3.260308226585365, 3.132723526371556, 3.281693453428603, 3.177900847132445, 3.041295781180152,
    3.312534683605866, 3.329499349013240, 3.118514324041841, 2.923853745882235, 3.124813576216742,
    2.981702430483371, 3.161278016612199, 3.084597096484042, 3.166026064279952, 3.117003596873106,
    3.295349821960578, 3.259504808225826, 2.995540015660871, 3.061394258866180, 3.328554883388017,
    3.261880589820434, 2.822347002397929, 3.131962594761643, 3.282954875838023, 3.234055915183763,
    3.027324686982992, 3.274404313682155, 3.197248406002883, 3.264361140872513, 3.160628295066115,
    3.209272382670677, 3.071421136873083, 3.010502938068735, 3.305737657714217, 3.170344610541292,
    3.266130171369458, 3.320063097395402, 3.315729402643100, 3.208384072639088, 3.181249191262749,
    2.859415216461144, 3.187902744364269, 3.311596357215612, 3.169062033810286, 3.217749793354097,
    3.225402481549961, 3.221765019685359, 3.255410138866728, 3.325674800370572, 3.048273001998695,
    3.326500118994799, 3.234708816485863, 3.220054202807461, 3.110568023745595, 3.269872147077259,
    3.310583784080306, 3.269529109179574, 3.299466803325946, 3.136458058137184, 3.231210192225986,
    3.295279416294099, 3.324025316377742, 3.086589299914914, 3.080711917331626, 3.299961784870010,
    3.160822768805444, 3.218402071776850, 3.090614250787016, 2.903846417164921, 3.144118574551773,
    3.261105793317888, 3.167075613324312, 3.114379956550572, 3.031575040914971, 2.997176034116328,
    3.281878069209475, 3.195567535359603, 3.327282814667293, 3.314752507878636, 3.265750789984699,
    3.142966121237202, 3.176099623661022, 3.122564808482211, 3.137758041242909, 3.046061509321867,
    3.089303884563070, 3.126377299166469, 3.160360249483786, 3.195105027512701, 3.331104306766276,
    3.297472768332374, 3.203294560752570, 3.241017709950695, 3.315869950142737, 3.116332892330282,
    3.182622495013987, 3.220209760115183, 3.240561204961064, 3.292092262119059, 3.069925445654988,
    3.292315646886571, 3.159887037954571, 3.249262709305422, 3.299335878635417, 3.206990389138094,
    3.280797902619757, 3.041215335777385, 3.138158502509901, 3.173704560780624, 3.300674287484424,
    3.264130288873192, 3.287173740923499, 3.283625170701435, 2.828721685903612, 3.201201583531176,
    3.283278335273858, 2.992419278405278, 2.813613778011380, 3.141023574840649, 3.143542875659574,
    3.177261503517847, 3.184236125334419, 3.211809609778761, 3.065261112951865, 3.222566518111646,
    3.325089050583717, 3.121717826441353, 3.268997611457189, 3.308662866127817, 3.195181822654548,
    3.125646643342935, 3.022563769521617, 3.305229802995095, 3.264786240367678, 3.102582506003813,
    3.326256020513736, 3.331926205430745, 3.331926205430745, 3.331926205430745, 3.331926205430745,
    3.331926205430745, 3.331926205430745, 3.331926205430745, 3.331926205430745, 3.331926205430745
};


// --- Structs ---
// DefiniÃ§Ã£o de uma estrutura para agrupar um valor (double) e um instante de amostragem (int).
// Isso Ã© Ãºtil para associar os dados ao momento em que foram coletados/calculados.
struct Dados {
    double valor; // Valor do dado (e.g., OCV, R0, Corrente, TensÃ£o, Temperatura, SoC, SoF).
    int k; // Instante de amostragem ou Ã­ndice de tempo.
};


// --- VariÃ¡veis Globais de EstruturaÃ§Ã£o (FreeRTOS Handles) ---
// Handles para filas (Queues), tarefas (Tasks), temporizadores (Timers) e semÃ¡foros (Mutex).
// Estes sÃ£o os blocos fundamentais para a comunicaÃ§Ã£o e sincronizaÃ§Ã£o no FreeRTOS.

// Queues (Filas): Usadas para comunicaÃ§Ã£o entre tarefas.

// msg_queue: Comentada para ser apagada no cÃ³digo final, sugerindo que era para depuraÃ§Ã£o ou prototipagem.
static QueueHandle_t msg_queue;
// sof_queue: Armazena o valor de SoF (State of Function) calculado para ser enviado.
static QueueHandle_t sof_queue;
// As filas comentadas abaixo (ocv_queue, R0_queue, etc.) indicam funcionalidades planejadas
// que foram posteriormente integradas de outra forma ou estÃ£o pendentes de implementaÃ§Ã£o.
// Ã importante notar que, se essas filas fossem usadas, elas tambÃ©m seriam criadas com xQueueCreate.
/*
static QueueHandle_t ocv_queue;
static QueueHandle_t R0_queue;
static QueueHandle_t soc_r0_queue;
static QueueHandle_t temp_r0_queue;
static QueueHandle_t soc_ocv_queue;
static QueueHandle_t temp_ocv_queue;
static QueueHandle_t corr_medida_queue;
static QueueHandle_t tensao_medida_queue;
*/

// Tasks (Tarefas): Handles para as tarefas criadas.
// sof_shen_handle: Handle para a tarefa que calcula o SoF pelo mÃ©todo de Shen.
static TaskHandle_t sof_shen_handle;
// envia_dados_handle: Handle para a tarefa responsÃ¡vel por enviar os dados (serialmente, neste caso).
static TaskHandle_t envia_dados_handle;
// Timers (Temporizadores): Handle para um temporizador de software do FreeRTOS.
// gerador_de_periodo: Timer que dispara periodicamente para coletar/atualizar dados.
static TimerHandle_t gerador_de_periodo;
// Mutex (SemÃ¡foros Mutuamente Exclusivos): Usados para proteger o acesso a recursos compartilhados.
// Garantem que apenas uma tarefa por vez possa modificar as variÃ¡veis globais Dados (OCV, R0, etc.).
SemaphoreHandle_t OCVMutex;   // Protege o acesso Ã  variÃ¡vel global OCV.
SemaphoreHandle_t R0Mutex;    // Protege o acesso Ã  variÃ¡vel global R0.
SemaphoreHandle_t IcMutex;    // Protege o acesso Ã  variÃ¡vel global Ic (Corrente).
SemaphoreHandle_t VcMutex;    // Protege o acesso Ã  variÃ¡vel global Vc (TensÃ£o).
SemaphoreHandle_t tempMutex;  // Protege o acesso Ã  variÃ¡vel global temp (Temperatura).
SemaphoreHandle_t socMutex;   // Protege o acesso Ã  variÃ¡vel global soc (SoC).


// InicializaÃ§Ã£o de Matrizes (comentada, mas declarada):
// float **L, **P, **X: VariÃ¡veis para ponteiros para ponteiros de float, indicando que seriam usadas
// para matrizes dinÃ¢micas, possivelmente para algoritmos como o filtro de Kalman.
// No cÃ³digo atual, nÃ£o sÃ£o inicializadas ou usadas, sugerindo uma funcionalidade futura ou removida.
float **L;
float **P;
float **X;

// VariÃ¡veis Globais (instÃ¢ncias da struct Dados):
// Usadas para armazenar os dados mais recentes de OCV, R0, corrente, tensÃ£o, temperatura, SoC e SoF.
Dados OCV;     // Open Circuit Voltage (TensÃ£o de Circuito Aberto).
Dados R0;      // ResistÃªncia interna.
Dados Ic;      // Corrente.
Dados Vc;      // TensÃ£o.
Dados temp;    // Temperatura.
Dados soc;     // State of Charge (Estado de Carga).
Dados SoFShen; // State of Function (Estado de FunÃ§Ã£o) calculado pelo mÃ©todo de Shen.
int kg;        // Contador global, provavelmente um "tick" de tempo para as amostras.

// --- VariÃ¡veis Globais de Unidades de Engenharia ---
static int T_amos = 10;       // Tempo de amostragem em milissegundos.
double U_min = 2.0;           // Limite mÃ­nimo de tensÃ£o operacional.
double U_max = 3.65;          // Limite mÃ¡ximo de tensÃ£o operacional.
double I_max_cur = 7.0;       // Limite mÃ¡ximo de corrente (corrente de corte?).
double BatteryCapacity = 1.4; // Capacidade da bateria.

// --- DefiniÃ§Ã£o das Tarefas (ProtÃ³tipos) ---
// DeclaraÃ§Ã£o das funÃ§Ãµes que serÃ£o executadas como tarefas do FreeRTOS.
void TaskEnviaDados(void *pvParameters);  // Tarefa para enviar dados via serial.
void TaskSofShen(void *pvParameters);     // Tarefa para calcular o SoF pelo mÃ©todo de Shen.
void TaskOCV (void *pvParameters);        // Tarefa para obter o OCV de uma Look-Up Table (LUT).
void TaskR0 (void *pvParameters);         // Tarefa para obter o R0 de uma Look-Up Table (LUT).
void TaskSofPlett(void *pvParameters);    // Tarefa para calcular o SoF pelo mÃ©todo de Plett.


void setup() {
    // Inicializa a comunicaÃ§Ã£o serial para depuraÃ§Ã£o e saÃ­da de dados.
    Serial.begin(115200);
    // Pequeno atraso para garantir que a serial esteja pronta.
    vTaskDelay(5000 / portTICK_PERIOD_MS);
    kg = 0; // Inicializa o contador de tempo global.

    // --- ConfiguraÃ§Ã£o de Hardware (Apagar depois) ---
    // pinMode(bot, INPUT): Configura o pino 'bot' (pino 18) como entrada.
    // Isso Ã© parte do cÃ³digo de teste e deve ser removido.
    pinMode(bot, INPUT);

    // --- InicializaÃ§Ã£o das Filas (Queues) ---
    // Cria as filas FreeRTOS. `xQueueCreate` aloca memÃ³ria para a fila e retorna um handle.
    // Ã crucial verificar se a criaÃ§Ã£o foi bem-sucedida (se o handle nÃ£o Ã© NULL).
    msg_queue = xQueueCreate(msg_queue_len, sizeof(int)); // Fila para mensagens (teste).
    sof_queue = xQueueCreate(msg_queue_len, sizeof(double)); // Fila para resultados do SoF.
    // As filas comentadas seguem o mesmo padrÃ£o de criaÃ§Ã£o, caso fossem implementadas.

    // --- InicializaÃ§Ã£o dos Mutex (SemÃ¡foros) ---
    // Cria os semÃ¡foros mutex. `xSemaphoreCreateMutex` aloca memÃ³ria para o mutex e retorna um handle.
    // Os mutexes sÃ£o usados para proteger as variÃ¡veis globais `Dados` de acesso simultÃ¢neo por mÃºltiplas tarefas,
    // garantindo a integridade dos dados (prevenindo condiÃ§Ãµes de corrida).
    OCVMutex = xSemaphoreCreateMutex();
    R0Mutex = xSemaphoreCreateMutex();
    IcMutex = xSemaphoreCreateMutex();
    VcMutex = xSemaphoreCreateMutex();
    tempMutex = xSemaphoreCreateMutex();
    socMutex = xSemaphoreCreateMutex();

    // --- CriaÃ§Ã£o das Tarefas (Tasks) ---
    // `xTaskCreate` Ã© a funÃ§Ã£o FreeRTOS para criar uma nova tarefa.
    // ParÃ¢metros:
    // 1. FunÃ§Ã£o da tarefa.
    // 2. Nome da tarefa (string, para depuraÃ§Ã£o).
    // 3. Tamanho da pilha (em bytes para ESP32). Ajustar este valor Ã© importante para evitar estouro de pilha.
    // 4. ParÃ¢metro a ser passado para a tarefa (NULL se nÃ£o houver).
    // 5. Prioridade da tarefa (quanto maior o nÃºmero, maior a prioridade). Prioridades 1, 2 e 3 sÃ£o usadas.
    // 6. Handle da tarefa (opcional, NULL se nÃ£o for necessÃ¡rio controlar a tarefa apÃ³s a criaÃ§Ã£o).

    // TaskEnviaDados: Prioridade 2.
    xTaskCreate(TaskEnviaDados, "Task Envia Dados", 2048, NULL, 2, &envia_dados_handle);

    // TaskSofShen: Prioridade 3 (maior prioridade para o cÃ¡lculo principal do SoF).
    xTaskCreate(TaskSofShen, "Task SoF Shen", 4096, NULL, 3, NULL);

    // TaskOCV: Prioridade 1.
    xTaskCreate(TaskOCV, "Task OCV", 2048, NULL, 1, NULL);

    // TaskR0: Prioridade 1.
    xTaskCreate(TaskR0, "Task R0", 2048, NULL, 1, NULL);

    // TaskSofPlett: Prioridade 1.
    xTaskCreate(TaskSofPlett, "Task Sof Plett", 4096, NULL, 1, NULL);


    // --- InicializaÃ§Ã£o do Timer de Software ---
    // `xTimerCreate` cria um temporizador de software.
    // ParÃ¢metros:
    // 1. Nome do timer (string).
    // 2. PerÃ­odo do timer (em ticks do FreeRTOS). `T_amos / portTICK_PERIOD_MS` converte ms para ticks.
    // 3. Auto-reload (pdTRUE para um timer periÃ³dico, pdFALSE para um one-shot).
    // 4. ID do timer (usado no callback, se necessÃ¡rio).
    // 5. FunÃ§Ã£o de callback que serÃ¡ chamada quando o timer expirar.
    gerador_de_periodo = xTimerCreate("Gera PerÃ­odo", T_amos / portTICK_PERIOD_MS, pdTRUE, (void *)0, periodoTimer);

    // Verifica se o timer foi criado com sucesso.
    if(gerador_de_periodo == NULL) {
        // Tratamento de erro se o timer nÃ£o for criado (e.g., falta de memÃ³ria).
    } else {
        vTaskDelay(1000 / portTICK_PERIOD_MS); // Pequeno atraso antes de iniciar o timer.
        // `xTimerStart` inicia o timer. `portMAX_DELAY` significa que a chamada bloquearÃ¡ indefinidamente
        // atÃ© que o timer seja iniciado com sucesso.
        xTimerStart(gerador_de_periodo, portMAX_DELAY);
    }
}

void loop() {
    // A funÃ§Ã£o loop() do Arduino IDE Ã© vazia em projetos FreeRTOS no ESP32,
    // pois a execuÃ§Ã£o principal Ã© gerenciada pelas tarefas FreeRTOS.
    // Qualquer cÃ³digo aqui seria executado em uma tarefa separada (o "loop task" padrÃ£o),
    // mas nÃ£o Ã© uma boa prÃ¡tica misturar muito com o FreeRTOS.
}

/*-------------------------------------------------/
/---------------------- Tarefas -------------------/
/------------------------------------------------ */

// VariÃ¡veis para medir o tempo de execuÃ§Ã£o (in, fn: inÃ­cio, fim; rn: resultado).
uint32_t in,fn, rn;

// TaskEnviaDados: ResponsÃ¡vel por imprimir os dados processados na serial.
void TaskEnviaDados(void *pvParameters) {
    int item = 0; // Ãndice para o array 'dados'.
    double sof;   // VariÃ¡vel para receber o valor de SoF da fila.

    while(1){ // Loop infinito, essencial para tarefas FreeRTOS.

        // Se 'jv' (contador global de amostras) atinge 'amostras' (200), imprime os dados coletados.
        if((jv == amostras)) {
            for(int i = 0; i < amostras; i++) {
                Serial.print(i);
                Serial.print("  ");
                Serial.printf("%.4f \n",dados[i]); // Imprime o Ã­ndice e o valor formatado.
            }
            jv = 0; // Reinicia o contador para a prÃ³xima sÃ©rie de amostras.
            press = false; // Reinicia a flag de pressÃ£o do botÃ£o.
        }

        // Tenta receber um valor de SoF da fila `sof_queue`.
        // `xQueueReceive` com `0` como tempo de espera Ã© uma operaÃ§Ã£o nÃ£o bloqueante.
        if(xQueueReceive(sof_queue, (void *)&sof, 0) == pdTRUE) {
            dados[item] = sof; // Armazena o SoF recebido no array.
            item++;            // Incrementa o Ã­ndice.
        }
        // Pequeno atraso para permitir que outras tarefas sejam executadas.
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }
}

// TaskSofPlett: Implementa o cÃ¡lculo do State of Function (SoF) usando o mÃ©todo de Plett.
// Esta tarefa acessa mÃºltiplas variÃ¡veis globais (OCV, R0, Ic, Vc, soc, temp) e, portanto,
// utiliza mutexes para garantir acesso seguro e sincronizado.
void TaskSofPlett(void *pvParameters){
    TickType_t lastTick = 0; // Armazena o Ãºltimo instante de amostragem processado.
    int c = 0; // Contador (nÃ£o usado diretamente, pode ser para depuraÃ§Ã£o).

    while(1) { // Loop infinito da tarefa.
        // SequÃªncia de aquisiÃ§Ã£o de mutexes:
        // Cada `xSemaphoreTake` tenta obter o mutex com um timeout de 1000ms.
        // Isso previne que a tarefa fique bloqueada indefinidamente se um mutex nunca for liberado.
        // A aninhamento `if` garante que todos os mutexes necessÃ¡rios sÃ£o obtidos antes de acessar os dados.
        if (xSemaphoreTake(OCVMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
            if (xSemaphoreTake(R0Mutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
                if (xSemaphoreTake(IcMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
                    if (xSemaphoreTake(VcMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
                        if (xSemaphoreTake(tempMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
                            if (xSemaphoreTake(socMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
                                // Verifica se os dados OCV, R0, Ic e Vc sÃ£o do mesmo instante de amostragem
                                // e se sÃ£o mais recentes do que o Ãºltimo processado.
                                // Isso Ã© crucial para garantir que os cÃ¡lculos sÃ£o feitos com dados consistentes.
                                if((OCV.k == R0.k) && (OCV.k == Ic.k) && (OCV.k == Vc.k) && (OCV.k > lastTick)) {
                                    // Chama a funÃ§Ã£o `sofPlett` para realizar o cÃ¡lculo do SoF.
                                    // Esta funÃ§Ã£o `sofPlett` (e `calcP_max`, `calcularOCV`, `calcularR0`)
                                    // nÃ£o estÃ¡ definida neste arquivo, indicando que estÃ¡ em outro lugar
                                    // (e.g., um arquivo .h ou .cpp separado para os algoritmos de cÃ¡lculo).
                                    double d = sofPlett(OCV.valor, R0.valor, Vc.valor, Ic.valor, soc.valor, temp.valor);
                                    // Envia o resultado do SoF para a fila `sof_queue`.
                                    // O timeout de 10ms permite que a tarefa espere um curto perÃ­odo se a fila estiver cheia.
                                    xQueueSend(sof_queue, (void *)&d, 10);
                                    c++; // Incrementa o contador.
                                    lastTick = OCV.k; // Atualiza o Ãºltimo tick processado.
                                }
                                // Libera os mutexes na ordem inversa de aquisiÃ§Ã£o para evitar deadlocks.
                                xSemaphoreGive(socMutex);
                            }
                            xSemaphoreGive(tempMutex);
                        }
                        xSemaphoreGive(VcMutex);
                    }
                    xSemaphoreGive(IcMutex);
                }
                xSemaphoreGive(R0Mutex);
            }
            xSemaphoreGive(OCVMutex);
        }
        // Pequeno atraso para permitir que outras tarefas sejam executadas.
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }
}

// TaskSofShen: Implementa o cÃ¡lculo do State of Function (SoF) usando o mÃ©todo de Shen.
// Similar Ã  TaskSofPlett, utiliza mutexes para acesso seguro Ã s variÃ¡veis globais.
void TaskSofShen(void *pvParameters){
    int lastTick = 0; // Armazena o Ãºltimo instante de amostragem processado.
    float a; // VariÃ¡vel nÃ£o utilizada.

    while(1){ // Loop infinito da tarefa.
        // SequÃªncia de aquisiÃ§Ã£o de mutexes, similar Ã  TaskSofPlett.
        if (xSemaphoreTake(OCVMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
            if (xSemaphoreTake(R0Mutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
                if (xSemaphoreTake(IcMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
                    if (xSemaphoreTake(VcMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
                        // Verifica consistÃªncia dos dados e se sÃ£o mais recentes.
                        if((OCV.k == R0.k) && (OCV.k == Ic.k) && (OCV.k == Vc.k) && (OCV.k > lastTick)) {
                            // Chama a funÃ§Ã£o `calcP_max` para o cÃ¡lculo do SoF de Shen.
                            SoFShen.valor = calcP_max(OCV.valor, R0.valor, Ic.valor, Vc.valor);
                            SoFShen.k = OCV.k; // Atualiza o instante de amostragem do SoF.
                            lastTick = OCV.k;  // Atualiza o Ãºltimo tick processado.
                            // `Serial.printf("%.4f \n",SoFShen.valor);` e `xQueueSend` estÃ£o comentados,
                            // indicando que esta tarefa pode estar em desenvolvimento ou que a saÃ­da
                            // Ã© tratada por outra tarefa (como TaskEnviaDados recebendo de `sof_queue`).
                        }
                        // Libera os mutexes.
                        xSemaphoreGive(VcMutex);
                    }
                    xSemaphoreGive(IcMutex);
                }
                xSemaphoreGive(R0Mutex);
            }
            xSemaphoreGive(OCVMutex);
        }
        // Pequeno atraso para permitir outras tarefas.
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }
}

// TaskOCV: ResponsÃ¡vel por calcular ou obter o Open Circuit Voltage (OCV) da bateria.
// No exemplo, simula a obtenÃ§Ã£o de uma Look-Up Table (LUT) usando dados de temperatura e SoC.
void TaskOCV(void *pvParameters){
    int lastTick = 0; // Ãltimo tick processado para consistÃªncia de dados.

    while(1){ // Loop infinito da tarefa.
        // Tenta obter os mutexes para temperatura e SoC.
        if (xSemaphoreTake(tempMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
            if (xSemaphoreTake(socMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
                // Verifica se os dados de temperatura e SoC sÃ£o consistentes e novos.
                if((temp.k == soc.k) && (temp.k > lastTick)) {
                    // Chama a funÃ§Ã£o `calcularOCV` (nÃ£o definida aqui) para obter o valor.
                    OCV.valor = calcularOCV(temp.valor, soc.valor);
                    OCV.k = temp.k;     // Atualiza o tick de OCV.
                    lastTick = temp.k;  // Atualiza o Ãºltimo tick processado.
                }
                // Libera os mutexes.
                xSemaphoreGive(socMutex);
            }
            xSemaphoreGive(tempMutex);
        }
        // Pequeno atraso.
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }
}

// TaskR0: ResponsÃ¡vel por calcular ou obter a ResistÃªncia Interna (R0) da bateria.
// Similar Ã  TaskOCV, simula a obtenÃ§Ã£o de uma LUT.
void TaskR0(void *pvParameters){
    int lastTick = 0; // Ãltimo tick processado.

    while(1){ // Loop infinito da tarefa.
        // LÃ³gica de teste para o botÃ£o:
        // if (digitalRead(bot)){ press = true; }
        // Se o botÃ£o for pressionado, a flag 'press' Ã© ativada.
        // Isso Ã© uma funcionalidade de teste e deve ser removida.

        // Tenta obter os mutexes para temperatura e SoC.
        if (xSemaphoreTake(tempMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
            if (xSemaphoreTake(socMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
                // Verifica consistÃªncia e novidade dos dados.
                if((temp.k == soc.k) && (temp.k > lastTick)) {
                    // Chama a funÃ§Ã£o `calcularR0` (nÃ£o definida aqui) para obter o valor.
                    R0.valor = calcularR0(temp.valor, soc.valor);
                    R0.k = temp.k;      // Atualiza o tick de R0.
                    lastTick = temp.k;  // Atualiza o Ãºltimo tick processado.
                }
                // Libera os mutexes.
                xSemaphoreGive(socMutex);
            }
            xSemaphoreGive(tempMutex);
        }
        // Pequeno atraso.
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }
}

// --- Callback dos Timers ---
// periodoTimer: FunÃ§Ã£o de callback para o timer `gerador_de_periodo`.
// Ã chamada periodicamente (a cada T_amos milissegundos) e Ã© responsÃ¡vel por simular
// a aquisiÃ§Ã£o de novas amostras de dados (temperatura, SoC, tensÃ£o, corrente).
void periodoTimer(TimerHandle_t xtimer) {
    kg++; // Incrementa o contador global de ticks.

    // Se o nÃºmero de amostras coletadas for menor que o total esperado (`amostras`).
    if ((jv < amostras)) {
        // Para cada tipo de dado (temperatura, SoC, tensÃ£o, corrente):
        // 1. Tenta obter o mutex correspondente para proteger a variÃ¡vel global.
        // 2. Se o mutex for obtido, atribui o valor da amostra do array de teste Ã  variÃ¡vel global.
        // 3. Atribui o `kg` (tick global) como o instante de amostragem (`k`) do dado.
        // 4. Libera o mutex.
        // Esta sequÃªncia garante que a tarefa `periodoTimer` atualiza os dados de forma atÃ´mica
        // e que outras tarefas que dependem desses dados nÃ£o os leiam em um estado inconsistente.

        if (xSemaphoreTake(tempMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
            temp.valor = tempp[jv];
            temp.k = kg;
            xSemaphoreGive(tempMutex);
        }
        if (xSemaphoreTake(socMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
            soc.valor = socm[jv];
            soc.k = kg;
            xSemaphoreGive(socMutex);
        }
        if (xSemaphoreTake(VcMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
            Vc.valor = tens[jv];
            Vc.k = kg;
            xSemaphoreGive(VcMutex);
        }
        if (xSemaphoreTake(IcMutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
            Ic.valor = corr[jv];
            Ic.k = kg;
            xSemaphoreGive(IcMutex);
        }

        jv++; // Incrementa o Ã­ndice para a prÃ³xima amostra.
    } else {
        // Se todas as amostras foram coletadas, esta seÃ§Ã£o (comentada) poderia ser usada
        // para redefinir `jv` ou realizar alguma aÃ§Ã£o final. No cÃ³digo atual, nÃ£o faz nada.
        // jv = 100;
    }
}