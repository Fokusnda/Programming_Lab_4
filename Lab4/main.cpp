#include <iostream>
#include <fstream>

using namespace std;

void InitArray(int* a, int* b)
{
    ifstream mass;
    mass.open("/Users/fokus/Documents/TUSUR/Программирование/Lab4/Lab4/mass1.txt");
    if (mass.is_open())
    {
        int i = 0;
        while (!mass.eof())
        {
            for (int j = 0; j < 8; j++)
            {
                mass >> a[j + i * 8];
            }
            i++;
        }
    }
    else cout << "Error (Невозможно открыть файл mass1.txt)" << endl;
    mass.close();
    
    mass.open("/Users/fokus/Documents/TUSUR/Программирование/Lab4/Lab4/mass2.txt");
    if (mass.is_open())
    {
        int i = 0;
        while (!mass.eof())
        {
            for (int j = 0; j < 8; j++)
            {
                mass >> b[j + i * 8];
            }
            i++;
        }
    }
    else cout << "Error (Невозможно открыть файл mass2.txt)" << endl;
    mass.close();
}

void FindC(int* c, int* a, int* b, int alpha)
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            c[j + i * 8] = alpha * a[j + i * 8] + b[j + i * 8];
        }
    }
}

void FindD(int* d, int* a, int* b)
{
    int temp = 0;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            for (int k = 0; k < 8; k++)
            {
                temp += a[k + i * 8] * b[j + k * 8];
            }
            d[j + i * 8] = temp;
            temp = 0;
        }
    }

    temp = 0;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8 - i - 1; j++)
        {
            if (d[7 + j * 8] > d[7 + (j+1) * 8])
            {
                temp = d[7 + (j+1) * 8];
                d[7 + (j+1) * 8] = d[7 + j * 8];
                d[7 + j * 8] = temp;
            }
        }
    }
}

void PrintArray(int* c, int* d)
{
    cout<<"Массв C:"<<endl;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j< 8; j++)
        {
            cout.setf(ios::showpos);
            cout<<c[j + i * 8]<<"\t";
            cout.unsetf(ios::showpos);
        }
        cout<<endl;
    }
    cout<<"----------------------------------------------------------------------"<<endl;
    cout<<"Массив D:"<<endl;
    for (int i = 0; i < 8; i++)
    {
        cout << setw(25) << right;
        for (int j = 0; j< 8; j++)
        {
            cout.setf(ios::showpos);
            cout<<d[j + i * 8]<<" ";
            cout.unsetf(ios::showpos);
        }
        cout<<endl;
    }
}

void OutputArray(int* c, int* d)
{
    ofstream of;
    of.open("/Users/fokus/Documents/TUSUR/Программирование/Lab4/Lab4/NewMass1.txt");
    if (of.is_open())
    {
        
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                of << c[j + i * 8] << " ";
            }
            of << endl;
        }
        
    }
    else cout << "Error (Невозможно открыть файл NewMass1.txt)" << endl;
    of.close();
    
    of.open("/Users/fokus/Documents/TUSUR/Программирование/Lab4/Lab4/NewMass2.txt");
    if (of.is_open())
    {
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                of << d[j + i * 8] << " ";
            }
            of << endl;
        }
    }
    else cout << "Error (Невозможно открыть файл NewMass2.txt)" << endl;
    of.close();
}

int main()
{
    int a[8][8], b[8][8], c[8][8], d[8][8];
    InitArray(*a, *b);
    FindC(*c, *a, *b, 5);
    FindD(*d, *a, *b);
    PrintArray(*c, *d);
    OutputArray(*c, *d);
    return 0;
}
