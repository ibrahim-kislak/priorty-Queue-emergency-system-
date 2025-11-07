#include <iostream>
#include <string>
using namespace std;

struct Patient
{
    int order;
    string fullName;
    int age;
    char sex;
    string medical_flag;
    string complaint;
    string triage;
    static int counter;
    Patient *next;

    Patient()
    {
        order = ++counter;
        next = nullptr;
    }
};
int Patient::counter = 0;

class PriortyQueue
{
private:
    Patient *on;

public:
    PriortyQueue() : on(nullptr) {}
    bool isEmpty() { return on == nullptr; }
    int getTriageLevel(Patient *p)
    {
        if (p->triage == "RED")
            return 3;
        if (p->triage == "YELLOW")
            return 2;
        else
        {
            return 1;
        }
    }

    void addPatient(Patient *p)
    {
        assignTriage(p);
        // p->order=counter++;
        if (on == nullptr)
        {
            on = p;
            p->next = nullptr;
            return;
        }
        if (comparePatients(p, on))
        {
            p->next = on;
            on = p;
            return;
        }

        Patient *curr = on;
        while (curr->next != nullptr && comparePatients(curr->next, p))
        {
            curr = curr->next;
        }
        p->next = curr->next;
        curr->next = p;
    }
    void assignTriage(Patient *p)
    {
        if (p->complaint == "chest pain" || p->complaint == "severe trauma")
        {
            p->triage = "RED";
            return;
        }
        if (p->complaint == "fever" || p->complaint == "fracture" || p->complaint == "abdominal pain")
        {
            p->triage = "YELLOW";
            return;
        }
        else
        {
            p->triage = "GREEN";
            return;
        }
    }
    bool comparePatients(Patient *p1, Patient *p2)
    {
        if (getTriageLevel(p1) > getTriageLevel(p2))
        {
            // red hasta
            return 1;
        }
        if (getTriageLevel(p1) == getTriageLevel(p2))
        {
            // aynı tehlike yaşa bak
            if (p1->age > p2->age)
            {
                return 1;
            } // p1 öncelikli
            if (p1->age == p2->age)
            {
                if (p1->sex == 'F' && p2->sex == 'M')
                {
                    return true;
                }
                if (p1->sex == 'M' && p2->sex == 'F')
                {
                    return false;
                }
                if (p1->order < p2->order)
                {
                    return true;
                }
            }
            else
            {
                return 0;
            } // p2 öncelikli
        }

        return 0;
        // yeşil hasta
    }

    void servePatient()
    {
        if (isEmpty())
        {
            return;
        }
        Patient *temp = on;
        cout << "Öndeki hasta alınıyor..."
             << "İsim: " << temp->fullName
             << "Yaş: " << temp->age
             << "Cinsiyet: " << temp->sex
             << "medical flag: " << temp->medical_flag
             << "Şikayet: " << temp->complaint
             << "Triyaj: " << temp->triage
             << "Hasta Sıra No: " << temp->order;
        on = on->next;

        delete temp;
    }
    void printQueue()
    {
        if (isEmpty())
        {
            cout << "Sıra boş";
        }
        Patient *curr = on;
        while (curr != nullptr)
        {
            cout << "Öndeki hasta alınıyor..."
                 << "İsim: " << curr->fullName
                 << "Yaş: " << curr->age
                 << "Cinsiyet: " << curr->sex
                 << "medical flag: " << curr->medical_flag
                 << "Şikayet: " << curr->complaint
                 << "Triyaj: " << curr->triage
                 << "Hasta Sıra No: " << curr->order;
            curr = curr->next;
        }
    }
};

int main()
{
    PriortyQueue pqueue;
    bool exit = true;
    int sec = 4;
    while (exit)
    {
        // main içindeki while döngüsü
        cout << "\n--- Acil Servis Kayıt Sistemi ---" << endl;
        cout << "1. Yeni Hasta Kaydı" << endl;
        cout << "2. Hastayı Çağır (Serve)" << endl;
        cout << "3. Kuyruğu Göster" << endl;
        cout << "4. Sistemden Çık" << endl;
        cout << "Lütfen yapacağınız işlemi seçiniz: ";
        cin >> sec;

        switch (sec)
        {
        case 1:
        {

            Patient *p = new Patient();
            cout << "Hasta ismi:" << endl;
            cin.ignore();
            getline(cin, p->fullName);
            cout << "Hasta Yaş: " << endl;
            cin >> p->age;
            cout << "Hasta Cinsiyeti: " << endl;
            cin >> p->sex;
            cout << "Hasta Medical flag:" << endl;
            cin >> p->medical_flag;
            cin.ignore();
            cout << "Şikayeti: " << endl;
            getline(cin , p->complaint);

            pqueue.addPatient(p);
            break;
        }
        case 2:
        {
            pqueue.servePatient();
            break;
        }
        case 3:
        {
            pqueue.printQueue();
            break;
        }
        case 4:
        {
            cout << "Çıkış yapılıyor" << endl;
            exit = false;
            break;
        }
        default:
        {
            cerr << "Hatalı giriş" << endl;
            break;
        }
        }
    }

    return 0;
}