Hokejists

Par programmu

Šī ir C++ spēle, kurā spēlētājam jāizvairās no šķēršļiem un jāsasniedz pretinieka vārti. Programmā ir vairākas grūtības pakāpes, un spēles rezultāti tiek saglabāti, lai tos varētu apskatīt arī nākamajā spēles palaišanas reizē.

Programmas uzbūve

Lai kodu būtu vieglāk saprast un tajā būtu ērtāk veikt izmaiņas, programma ir sadalīta vairākos failos. Katrs fails atbild par noteiktu programmas daļu.

main.cpp ir programmas sākuma fails. Tajā atrodas galvenais spēles cikls, kas nodrošina programmas darbību.

Game.h satur kopīgos iestatījumus, datu tipus, klašu aprakstus un funkciju deklarācijas. Šo failu izmanto pārējās programmas daļas.

Globals.cpp satur spēlē izmantotos kopīgos mainīgos.

Utils.cpp satur palīgfunkcijas un informāciju par spēles grūtības pakāpēm.

GameLogic.cpp atbild par spēles loģiku, piemēram, šķēršļu izveidi, spēlētāja atiestatīšanu un spēles sākšanu.

Records.cpp nodrošina labāko rezultātu ielādi un saglabāšanu.

Rendering.cpp satur funkcijas, kas palīdz attēlot spēles elementus ekrānā.

Screens.cpp atbild par spēles ekrāniem, piemēram, vārda ievadi, galveno izvēlni un pašu spēles procesu.

Resources.cpp nodrošina attēlu, fontu un skaņu ielādi.

Arguments.cpp apstrādā programmas palaišanas laikā norādītos komandrindas argumentus.

Kā palaist programmu

Lai palaistu spēli, datorā jābūt uzstādītam C++ kompilatoram un raylib bibliotēkai. Visi .cpp faili ir jākompilē kopā, jo tie veido vienu programmu.

Piemērs kompilēšanai Windows vidē, izmantojot MinGW:

g++ main.cpp Globals.cpp Utils.cpp GameLogic.cpp Records.cpp Rendering.cpp Screens.cpp Resources.cpp Arguments.cpp -o Hokejists -lraylib -lopengl32 -lgdi32 -lwinmm

Pēc veiksmīgas kompilēšanas var palaist izveidoto Hokejists.exe failu.

Svarīgi

Spēles attēliem, skaņām un failam best_times.txt jāatrodas tajā pašā darba mapē, no kuras tiek palaista programma, lai spēle varētu atrast nepieciešamos resursus un saglabāt rezultātus.

Failu sadalījums tika veikts, lai programmas kods būtu pārskatāmāks un katru funkcionalitātes daļu varētu vieglāk atrast, labot un papildināt.
