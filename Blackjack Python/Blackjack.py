import time 
import random


def build_card(karte):
    if karte == 10:
        return f"     ____ \n    |{karte}  |\n    | ♥  |\n    |  {karte}|\n     ---- "
    return f"     ____ \n    |{karte}   |\n    | ♥  |\n    |   {karte}|\n     ---- "

def anfangssumme_berechnen(karte1, karte2, status, summe):
    return symbol_berechnen(karte1, status, summe) + symbol_berechnen(karte2, status, summe)

def symbol_berechnen(karte, status, summe):
    if isinstance(karte, int):
       return karte
    if karte ==  "A":
        if status == "spieler":
            if summe < 11:
                return 11
            else:
                return 1
        if status == "dealer":
            if summe < 11:
                return 11
            else:
                return 1
    else:
        return 10

def pick_card(karten):
    zahl = random.choice(karten)
    print(build_card(zahl))
    return zahl

def endsumme_berechnen(summe, neue_karte, status):
    return summe + symbol_berechnen(neue_karte, status, summe)

karten = [2, 3, 4, 5, 6, 7, 8, 9, 10, "J", "Q", "K", "A"]


print("===================================\n🂡 Willkommen zu Blackjack! 🃏\n===================================\nZiel: Erreiche genau 21 Punkte!\n===================================\nViel Glück! 🍀\n===================================\n")

if  input("           Drücke Enter: ") == "":
    print("\nEs geht los!")
    print("")
    print("Deine Karten:")

status = "spieler"

karte1 = pick_card(karten)
time.sleep(2)
karte2 = pick_card(karten)

summe_spieler = 0
summe_spieler = anfangssumme_berechnen(karte1, karte2, status, summe_spieler)
print(f"Deine Startsumme: {summe_spieler}")


while  summe_spieler < 21:
    eingabe = input("Möchtest du noch eine Karte? (Y/n): ")
    if eingabe in ["Y", "y", ""]:
        neue_karte = pick_card(karten)
        summe_spieler = endsumme_berechnen(summe_spieler, neue_karte, status)
        print(f"Dein Ergebnis: {summe_spieler}")
    elif  eingabe in ["n", "N"]:
        print(f"Dein Ergebnis: {summe_spieler}")
        break
        
status = "dealer"

print("\nStartsumme des Dealers:")

karte = pick_card(karten)
summe_dealer = 0
summe_dealer = symbol_berechnen(karte, status, summe_dealer)
time.sleep(2)

while  summe_dealer < 17:
    summe_dealer = endsumme_berechnen(summe_dealer, pick_card(karten), status)
    time.sleep(2)

print(f"Das Ergebnis des Dealers ist: {summe_dealer}\n")

if summe_spieler == summe_dealer or summe_spieler > 21 and 21 < summe_dealer:
    print("===================================\n🔄 Unentschieden!\nNiemand hat dieses Mal gewonnen\n===================================\n")
elif summe_spieler == 21 and summe_dealer != 21 or  summe_spieler < 21 and summe_dealer > 21:
    print("===================================\n🎉 Glückwunsch! Du hast gewonnen!\nDu hast die 21 erreicht!\n===================================\n")
elif summe_spieler != 21 and summe_dealer == 21 or  summe_spieler > 21 and summe_dealer < 21:
    print("===================================\n💔 Du hast verloren!\nDer Dealer hat die 21 erreicht\n===================================\n")
elif 21 - summe_spieler < 21 - summe_dealer:
    print("===================================\n🎉 Glückwunsch! Du hast gewonnen!\nDu bist näher an 21 als der Dealer\n===================================\n")
elif 21 - summe_spieler > 21 - summe_dealer:
    print("===================================\n💔 Du hast verloren!\nDer Dealer ist näher an der 21 als du\n===================================\n")

input()

# spieler = dealer || spieler > 21 && 21 < dealer                     => Unentschieden (Push)

# spieler  = 21  dealer != 21 || spieler < 21 && dealer > 21          => Spieler gewinnt

# spieler != 21  dealer  = 21 || spieler > 21 && dealer < 21          => Dealer gewinnt

# if spieler < 21 && dealer < 21 wer näher dran?                      => Wer näher

