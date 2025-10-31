# Spartos analizė (v1.0)
## Strategijų spartos patikrinimas: Duomenų rūšiavimas į dvi kategorijas

*Vector*
| File'o eilučių skaičius | Mano strategija | Strategija 1 | Strategija 2 | Strategija 3 (find_if)|
|----------------|----------------|----------------|----------------| ----------------|
| 1,000          | 0.00589383 | 0.0006075 | 0.000504959 | 0.0006215 |
| 10,000         | 0.0311602 | 0.00238529 | 0.00189517 | 0.00818954 |
| 100,000        | 0.0511892 | 0.021661 | 0.0164816 | 0.035864 |
| 1,000,000      | 2.02043 | 0.248816 | 0.188826 | 0.169597 |
| 10,000,000     | 19.8979 | 3.6581 | 2.7284  | 2.82139 |

*List*
| File'o eilučių skaičius | Mano strategija | Strategija 1 | Strategija 2 | Strategija 3 (find_if)|
|----------------|----------------|----------------|----------------| ----------------|
| 1,000          | 0.00205967 | 0.000496042 | 0.000170584 | 0.000620875 |
| 10,000         | 0.0212031 | 0.0019345 | 0.00253388 | 0.00794133 |
| 100,000        | 0.193866 | 0.0186416 | 0.0185873 | 0.0424548 |
| 1,000,000      | 1.98218 | 0.204967 | 0.342036 | 0.246607 |
| 10,000,000     | 36.4897 | 2.41152 | 4.448428 | 3.01273 |

# Spartos analizė (v0.3)
Pastaba: kadanga padariau kodo patobulinimų, pakartojau spartos analizė su vektoriais su nauju kodu.

Testavimo sistemos parametrai:
- CPU: Apple M2, 8 branduolių (4 našumo + 4 efektyvumo), 3.49 GHz
- RAM: 8 GB unified atmintis
- Saugykla: 256 GB SSD
- OS: macOS Ventura 13.x

*Vector*
| File'o eilučių skaičius | Duomenų nuskaitymas (s) | Rūšiavimas į dvi kategorijas (s) | Išvedimas į du file'us (s) |
|----------------|----------------|----------------|----------------|
| 1,000          | 0.0143587 | 0.000720792 | 0.00589383 | 
| 10,000         | 0.114136 | 0.00434504 | 0.0311602 | 
| 100,000        | 0.444041 | 0.0348334 | 0.214821 |
| 1,000,000      | 4.40139 | 0.346727 | 2.02043 |
| 10,000,000     | 55.369 | 5.34117 | 19.8979 |

*List*
| File'o eilučių skaičius | Duomenų nuskaitymas (s) | Rūšiavimas į dvi kategorijas (s) | Išvedimas į du file'us (s) |
|----------------|----------------|----------------|----------------|
| 1,000          | 0.0145892 | 0.000214166 | 0.00205967 | 
| 10,000         | 0.122912 | 0.00291904 | 0.0212031 | 
| 100,000        | 0.484329 | 0.0511892 | 0.193866 |
| 1,000,000      | 4.66112 | 0.648072 | 1.98218 |
| 10,000,000     | 57.8563 | 14.9071 | 36.4897 |

Taip pat pateikiamas pavyzdys kaip buvo nurodomas objekto saugojimas atmintyje:
(Nuotraukoje pateikta vector konteinerio naudojimo atveju)

<img width="385" height="175" alt="image" src="https://github.com/user-attachments/assets/4f5175d4-9772-473a-9937-b653da5c0751" />



# Spartos analizė (v0.2)

## Sugeneruojami atsitiktiniai file'ai
- Atsitiktinis kiekis namų darbų (gali būti nuo 1 iki 20 namų darbų);
- Vardai ir pavardės šabloninės;

| Eilučių kiekis | Bandymas 1 (s) | Bandymas 2 (s) | Bandymas 3 (s) | Vidurkis (s) |
|----------------|----------------|----------------|----------------|--------------|
| 1,000          | 0.0109772 (7 ND)| 0.007392 (1 ND)| 0.0169882 (8 ND)| **0.0114**|
| 10,000         | 0.0494063 (3 ND)| 0.0635949 (10 ND)| 0.0619037 (10 ND)| **0.0574**|
| 100,000        | 0.31102 (2 ND)| 0.397292 (5 ND)| 0.0593274 (6 ND)| **0.25577**|
| 1,000,000      | 2.44655 (1 ND)| 2.92129 (5 ND)| 2.64988 (4 ND)| **2.688**|
| 10,000,000     | 33.0758 (8 ND)| 21.1361 (1 ND)| 24.8245 (3 ND)| **26.343**|

## Kita spartos analizės dalis
| File'o eilučių skaičius | Duomenų nuskaitymas (s) | Rūšiavimas į dvi kategorijas (s) | Išvedimas į du file'us (s) |
|----------------|----------------|----------------|----------------|
| 1,000          | 0.0178124 | 0.00161804 | 0.00682213 | 
| 10,000         | 0.126219 | 0.00879004 | 0.0266387 | 
| 100,000        | 0.45203 | 0.0583921 | 0.252658 |
| 1,000,000      | 4.29845 | 0.653084 | 2.69596 |
| 10,000,000     | 55.1097 | 9.46333 | 27.0316 |



