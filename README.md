# Restorano mini apskaitos sistema (klasė ir dinaminis masyvas)

5 praktinė užduotis: tas pats pusryčių užsakymų uždavinys kaip 4 užduotyje, tik vietoj struktūros naudojama klasė `MenuItem`, o vietoj vektoriaus – dinaminis masyvas (`new[]` / `delete[]`).

## Kompiliavimas ir paleidimas

```
g++ -std=c++17 -o restoranas main.cpp
./restoranas
```

`menu.txt` turi būti aplanke, iš kurio paleidžiama programa. Formatas: `pavadinimas,kaina` (viena eilutė – vienas patiekalas).

## Failai

- `main.cpp` – programos kodas
- `menu.txt` – pusryčių meniu
- `receipt.txt` – sąskaitos pavyzdys
