import os
import subprocess
import sys

def clear_screen():
    os.system('cls' if os.name == 'nt' else 'clear')

def list_filters():
    filters = [
        "filtre_gain",
        "filtre_passe_bande",
        "filtre_passe_bas",
        "filtre_passe_haut",
        "filtre_RMS"
    ]
    return filters

def open_arduino_ide(ino_path):
    try:
        if os.name == 'nt':
            subprocess.Popen(['start', '', ino_path], shell=True)
        elif sys.platform == 'darwin':
            subprocess.Popen(['open', ino_path])
        else:
            subprocess.Popen(['arduino', ino_path])
        print(f"\n✅ Arduino IDE ouvert avec : {ino_path}")
        print("Vous pouvez maintenant compiler et téléverser le programme.")
    except Exception as e:
        print(f"\n❌ Erreur lors de l'ouverture : {e}")

def main():
    clear_screen()
    print("=" * 50)
    print("   LANCEUR DE FILTRES TEENSY")
    print("=" * 50)
    
    filters = list_filters()
    
    print("\nFiltres disponibles :\n")
    for i, filter_name in enumerate(filters, 1):
        print(f"  {i}. {filter_name}")
    print(f"  0. Quitter")
    
    while True:
        try:
            choice = input("\nChoisissez un filtre (0-5) : ").strip()
            choice_num = int(choice)
            
            if choice_num == 0:
                print("\n👋 Au revoir !")
                sys.exit(0)
            
            if 1 <= choice_num <= len(filters):
                selected_filter = filters[choice_num - 1]
                ino_path = os.path.join(selected_filter, f"{selected_filter}.ino")
                
                if os.path.exists(ino_path):
                    print(f"\n🚀 Lancement de {selected_filter}...")
                    open_arduino_ide(ino_path)
                    break
                else:
                    print(f"\n❌ Fichier introuvable : {ino_path}")
            else:
                print("\n❌ Choix invalide. Entrez un nombre entre 0 et 5.")
        
        except ValueError:
            print("\n❌ Veuillez entrer un nombre valide.")
        except KeyboardInterrupt:
            print("\n\n👋 Programme interrompu.")
            sys.exit(0)

if __name__ == "__main__":
    main()