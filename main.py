import subprocess
from pathlib import Path

FILTERS = {
    "1": ("Filtre RMS", "filtre_RMS/Projet/Projet.ino"),
    "2": ("Filtre Gain", "filtre_gain/Projet/Projet.ino"),
    "3": ("Passe Bas", "filtre_passe_bas/Projet/Projet.ino"),
    "4": ("Passe Bande", "filtre_passe_bande/Projet/Projet.ino"),
    "5": ("Passe Haut", "filtre_passe_haut/Projet/Projet.ino"),
}

def wsl_to_windows_path(p: Path) -> str:
    return subprocess.check_output(["wslpath", "-w", str(p)], text=True).strip()

def find_arduino_ide_wsl_path() -> Path | None:
    ide_dir = Path("/mnt/c/Users/annag/AppData/Local/Programs/Arduino IDE")
    if ide_dir.exists():
        preferred = [
            ide_dir / "Arduino IDE.exe",
            ide_dir / "ArduinoIDE.exe",
            ide_dir / "arduino-ide.exe",
        ]
        for p in preferred:
            if p.exists():
                return p

        # sinon, prend un exe qui contient "arduino"
        for p in sorted(ide_dir.glob("*.exe")):
            if "arduino" in p.name.lower():
                return p

        # dernier recours: premier exe
        exes = sorted(ide_dir.glob("*.exe"))
        if exes:
            return exes[0]

    return None

def open_arduino_with_sketch(ide_wsl: Path, sketch_wsl: Path) -> None:
    ide_win = wsl_to_windows_path(ide_wsl)
    sketch_win = wsl_to_windows_path(sketch_wsl)
    subprocess.Popen(["cmd.exe", "/c", "start", "", ide_win, sketch_win])

def main():
    print("Choisis le programme à ouvrir dans Arduino IDE :")
    for k, (name, _) in FILTERS.items():
        print(f"  {k}. {name}")

    choice = input("Ton choix (1-5) : ").strip()
    if choice not in FILTERS:
        print("Choix invalide.")
        return

    root = Path(__file__).parent.resolve()
    _, rel = FILTERS[choice]
    sketch = (root / rel).resolve()

    if not sketch.exists():
        print("Fichier introuvable :", sketch)
        return

    ide = find_arduino_ide_wsl_path()
    if not ide:
        print("Je ne trouve pas l'exécutable Arduino IDE.")
        print('Regarde le contenu de : /mnt/c/Users/annag/AppData/Local/Programs/Arduino IDE')
        return

    open_arduino_with_sketch(ide, sketch)
    print("✅ Ouverture Arduino IDE avec :", sketch)

if __name__ == "__main__":
    main()