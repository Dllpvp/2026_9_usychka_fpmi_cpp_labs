#ifndef UTILITY_H_INCLUDED
#define UTILITY_H_INCLUDED




#include <iostream>
#include <string>
#include <vector>
#include <deque>
#include <list>
#include <fstream>

using namespace std;

class Trek {
public:
    int id;              // UnikalnyjIdentifikator
    string nazvanie;
    string ispolniteli;
    int dlitelnost;

    Trek() {
        id = 0;
        dlitelnost = 0;
    }

    Trek(int novId, string novNazvanie, string novIspolniteli, int novDlitelnost) {
        id = novId;
        nazvanie = novNazvanie;
        ispolniteli = novIspolniteli;
        dlitelnost = novDlitelnost;
    }

    void vyvesti(ostream& potok) {
        potok<<"-> | " << id << " || " << nazvanie << " || " << ispolniteli << " || ";
        potok << dlitelnost / 60 << ":";
        if (dlitelnost % 60 < 10) {
            potok << "0";
        }
        potok << dlitelnost % 60 << endl;
    }
};


class MenedzherMuzyki {
private:
    vector<Trek> plejlist;
    deque<Trek> ochered;
    list<Trek> istoriya;

    int tekushchiy;
    int limitIstorii;
    int shagSohraneniya;
    int schetchik;

    // TODO------
    int naytiPoId(int id) {
        for (int i = 0; i < (int)plejlist.size(); i++) {
            if (plejlist[i].id == id) {
                return i;
            }
        }
        return -1;
    }

    // Autosohranenije kazhdyje K trekov
    void dobavitVIstoriyu(Trek t) {
        istoriya.push_front(t);
        while ((int)istoriya.size() > limitIstorii) {
            istoriya.pop_back();
        }
        schetchik++;
        if (schetchik >= shagSohraneniya) {
            sohranitIstoriyu();
            schetchik = 0;
        }
    }

    void igratPoIndeksu(int indeks) {
        tekushchiy = indeks;
        cout << "Играет: ";
        plejlist[indeks].vyvesti(cout);
        dobavitVIstoriyu(plejlist[indeks]);
    }

public:
    MenedzherMuzyki(int m, int k) {
        if (m < 1) m = 1;
        if (k < 1) k = 1;
        limitIstorii = m;
        shagSohraneniya = k;
        tekushchiy = -1;
        schetchik = 0;
    }



    bool dobavitTrek(Trek t) {
        if (naytiPoId(t.id) != -1) {
            cout << "Ошибка: трек с id " << t.id << " уже есть" << endl;
            return false;
        }
        plejlist.push_back(t);
        cout << "Трек добавлен в плейлист" << endl;
        return true;
    }



    void pechatPlejlist() {
        if (plejlist.empty()) {
            cout << "Плейлист пуст" << endl;
            return;
        }
        cout << "--- Основной плейлист ---" << endl;
        for (int i = 0; i < (int)plejlist.size(); i++) {
            cout << i + 1 << ") ";
            if (i == tekushchiy) {
                cout << "(играет) ";
            }
            plejlist[i].vyvesti(cout);
        }
    }

    bool vklyuchitPoNomeru(int n) {
        if (n < 1 || n > (int)plejlist.size()) {
            cout << "Нет трека с номером " << n << endl;
            return false;
        }
        igratPoIndeksu(n - 1);
        return true;
    }

    void peremotatVpered(int n) {
        if (plejlist.empty()) {
            cout << "Плейлист пуст" << endl;
            return;
        }
        if (n < 1) {
            cout << "N должно быть больше 0" << endl;
            return;
        }
        if (tekushchiy == -1) {
            tekushchiy = 0;
        }
        int indeks = tekushchiy;
        for (int i = 0; i < n; i++) {
            indeks++;
            if (indeks >= (int)plejlist.size()) {
                indeks = 0;
            }
        }
        igratPoIndeksu(indeks);
    }

    void peremotatNazad(int n) {
        if (plejlist.empty()) {
            cout << "Плейлист пуст" << endl;
            return;
        }
        if (n < 1) {
            cout << "N должно быть больше 0" << endl;
            return;
        }
        if (tekushchiy == -1) {
            tekushchiy = 0;
        }
        int indeks = tekushchiy;
        for (int i = 0; i < n; i++) {
            indeks--;
            if (indeks < 0) {
                indeks = (int)plejlist.size() - 1;
            }
        }
        igratPoIndeksu(indeks);
    }

    void pomenyatMestami(int n1, int n2) {
        int i1 = n1 - 1;
        int i2 = n2 - 1;
        if (i1 < 0 || i1 >= (int)plejlist.size() || i2 < 0 || i2 >= (int)plejlist.size()) {
            cout << "Неверные номера треков" << endl;
            return;
        }
        Trek zapas = plejlist[i1];
        plejlist[i1] = plejlist[i2];
        plejlist[i2] = zapas;


        if (tekushchiy == i1) {
            tekushchiy = i2;
        }
        else if (tekushchiy == i2) {
            tekushchiy = i1;
        }
        cout << "Треки " << n1 << " и " << n2 << " поменялись местами" << endl;
    }

    //IgratDalshe--ochered
    bool dobavitVOchered(int id, bool vNachalo) {
        int indeks = naytiPoId(id);
        if (indeks == -1) {
            cout << "Трек с id " << id << " не найден в плейлисте" << endl;
            return false;
        }
        if (vNachalo) {
            ochered.push_front(plejlist[indeks]);
            cout << "Трек сыграет следующим" << endl;
        }
        else {
            ochered.push_back(plejlist[indeks]);
            cout << "Трек добавлен в конец очереди" << endl;
        }
        return true;
    }

    void pechatOchered() {
        if (ochered.empty()) {
            cout << "Очередь пуста" << endl;
            return;
        }
        cout << "--- Очередь \"Играть далее\" ---" << endl;
        int nomer = 1;
        for (Trek t : ochered) {
            cout << nomer << ") ";
            t.vyvesti(cout);
            nomer++;
        }
    }

    void igratDalshe() {
        if (!ochered.empty()) {
            Trek t = ochered.front();
            ochered.pop_front();
            cout << "Играет из очереди: ";
            t.vyvesti(cout);
            dobavitVIstoriyu(t);
            return;
        }
        peremotatVpered(1);
    }

    //IstorijaProsluchivanija
    void pechatIstorii() {
        if (istoriya.empty()) {
            cout << "История пуста" << endl;
            return;
        }
        cout << "--- История прослушиваний ---" << endl;
        int nomer = 1;
        for (Trek t : istoriya) {
            cout << nomer << ") ";
            t.vyvesti(cout);
            nomer++;
        }
    }

    void sohranitIstoriyu() {
        ofstream fayl("history.txt");
        if (!fayl.is_open()) {
            cout << "Не удалось открыть history.txt" << endl;
            return;
        }
        fayl << "История прослушиваний" << endl;
        int nomer = 1;
        for (Trek t : istoriya) {
            fayl << nomer << ") ";
            t.vyvesti(fayl);
            nomer++;
        }
        fayl.close();
        cout << "История записана в history.txt" << endl;
    }



    bool udalitIzIstorii(int id) {
        bool udaleno = false;
        list<Trek>::iterator it = istoriya.begin();
        while (it != istoriya.end()) {
            if (it->id == id) {
                it = istoriya.erase(it);
                udaleno = true;
            }
            else {
                it++;
            }
        }
        if (!udaleno) {
            cout << "В истории нет трека с id " << id << endl;
            return false;
        }
        sohranitIstoriyu();
        cout << "Трек удалён из истории" << endl;
        return true;
    }
};


#endif // UTILITY_H_INCLUDED
