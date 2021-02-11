//Версия 0.1 от 17.05.2014  Автор: Гребеножко М.В.  
//Версия 0.2 от 24.01.2015  Автор: Гребеножко М.В.  - дописан алгоритм движения
//Версия 0.3 от 28.01.2015  Автор: Гребеножко М.В.  - дописан алгоритм движения
//Версия 0.4 от 31.01.2015  Автор: Гребеножко М.В.  - добавлены 2 светодиода
//Версия 0.5 от 12.02.2015  Автор: Гребеножко М.В.  - добавлены ещё 3 светодиода
//Версия 0.5.1 от 12.02.2015  Автор: Гребеножко М.В.  - была ошибка
//Версия 0.5.2 от 25.02.2015  Автор: Гребеножко М.В.  - уменьшены таймера
//Версия 0.5.3 от 21.04.2016  Автор: Гребеножко М.В.  - добавлен бипер на 3 пин, led2 перенёс с 3го на 7 пин 

//The Robot  -  Се Робот

#include "Ultrasonic.h"

// sensor connected to:
Ultrasonic ultrasonic(5, 6);

char incomingbyte; // переменная для приема данных
//motors A (RIGHT)
int R_A_IA = 9; // A-IA
int R_A_IB = 10; // A-IB
//motors B (LEFT)
int L_B_IA = 11; // B-IA
int L_B_IB = 12; // B-IB

//пины 
int But=8;       //кнопка запуска/останова
int led1=2;      //светодиоды передние - фары
int led2=7;      //светодиоды задние - стопаки
int led3=4;      //светодиод задний - задний ход
int beeper(3); //Пин Arduino к которому подключен I/O Buzzer

int RandMiddle=16384;//середина диапазона RAND_MAX (32 767)
int cyclic=100;   //время выполнения цикла
int cycinsec;     //циклов в секунде
int pause;        //пауза
float UstRazvorot=0.5;  //время разворота
int UstBack=1;      //время движения назад
int UstStop=1;      //время остановки
float distmin=60;   //минимальное расстояние до препятствия

float timer=0;       //таймер разворота
int timerGo=0;     //таймер движения
int stat=600;      //статус: 100 - вперёд; 200 - назад; 300 - влево; 400-вправо; 500 - разворот; 600 - стоп
boolean ButStat=false;  //состояние кнопки

boolean go=false;  //признак начала движения после старта
boolean gof=false; //флаг движения вперёд
boolean gol=false; //флаг движения влево
boolean gor=false; //флаг движения вправо
boolean gob=false; //флаг движения назад
boolean gos=false; //флаг остановки
float dist_cm;     //расстояние до препятствия
float dist_old;    //расстояние до препятствия, старое. для усреднения

//бипер
int note = 7;     //текущая нота
int durnote;      //длительность ноты
int herz=12000;   //сигнал при развороте

//SUPER MARIO THEME - мелодия при движении вперёд
int melody[] = {660,660,660,510,660,770,380,510,380,320,440,480,450,430,380,660,760,860,700,760,660,520,580,480,510,380,320,440,480,450,430,380,660,760,860,700,760,660,520,580,480,500,760,720,680,620,650,380,430,500,430,500,570,500,760,720,680,620,650,1020,1020,1020,380,500,760,720,680,620,650,380,430,500,430,500,570,585,550,500,380,500,500,500,500,760,720,680,620,650,380,430,500,430,500,570,500,760,720,680,620,650,1020,1020,1020,380,500,760,720,680,620,650,380,430,500,430,500,570,585,550,500,380,500,500,500,500,500,500,500,580,660,500,430,380,500,500,500,500,580,660,870,760,500,500,500,500,580,660,500,430,380,660,660,660,510,660,770,380};
int durnotes[] = {100,100,100,100,100,100,100,100,100,100,100,80,100,100,100,80,50,100,80,50,80,80,80,80,100,100,100,100,80,100,100,100,80,50,100,80,50,80,80,80,80,100,100,100,100,150,150,100,100,100,100,100,100,100,100,100,100,150,200,80,80,80,100,100,100,100,100,150,150,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,150,150,100,100,100,100,100,100,100,100,100,100,150,200,80,80,80,100,100,100,100,100,150,150,100,100,100,100,100,100,100,100,100,100,100,100,100,60,80,60,80,80,80,80,80,80,60,80,60,80,80,80,80,80,60,80,60,80,80,80,80,80,80,100,100,100,100,100,100,100};
int pausenotes[] ={150,300,300,100,300,550,575,450,400,500,300,330,150,300,200,200,150,300,150,350,300,150,150,500,450,400,500,300,330,150,300,200,200,150,300,150,350,300,150,150,500,300,100,150,150,300,300,150,150,300,150,100,220,300,100,150,150,300,300,300,150,300,300,300,100,150,150,300,300,150,150,300,150,100,420,450,420,360,300,300,150,300,300,100,150,150,300,300,150,150,300,150,100,220,300,100,150,150,300,300,300,150,300,300,300,100,150,150,300,300,150,150,300,150,100,420,450,420,360,300,300,150,300,150,300,350,150,350,150,300,150,600,150,300,350,150,150,550,325,600,150,300,350,150,350,150,300,150,600,150,300,300,100,300,550,575};

void setup()
{
  cycinsec=1000/cyclic;
  Serial.begin(9600);
  //motors RIGHT
  pinMode(R_A_IA,OUTPUT);
  digitalWrite(R_A_IA, HIGH);
  pinMode(R_A_IB,OUTPUT);
  digitalWrite(R_A_IB, HIGH);
  //motors LEFT
  pinMode(L_B_IA,OUTPUT);
  digitalWrite(L_B_IA, HIGH);  
  pinMode(L_B_IB,OUTPUT);
  digitalWrite(L_B_IB, HIGH);   
  pinMode(But, INPUT);   
  digitalWrite(But,HIGH);  
  pinMode(led1, OUTPUT);
  digitalWrite(led1, LOW);
  pinMode(led2, OUTPUT);
  digitalWrite(led2, LOW);  
  pinMode(led3, OUTPUT);
  digitalWrite(led3, LOW);  

//переписать время в соответствии с цикличностью
  UstRazvorot=UstRazvorot*cycinsec;
  UstBack=UstBack*cycinsec;
  UstStop=UstStop*cycinsec;

//мелодия при включении
  for (note = 0; note < 7; note++) {
    durnote = durnotes[note];
    tone(beeper, melody[note],durnote);
    delay(pausenotes[note]);  
  }
}

void go_forward(){
  //motors LEFT
  digitalWrite(L_B_IA, HIGH);  
  digitalWrite(L_B_IB, LOW); 
  //motors RIGHT
  digitalWrite(R_A_IA, LOW);
  digitalWrite(R_A_IB, HIGH);
  }

void go_back(){
  //motors LEFT
  digitalWrite(L_B_IA, LOW);  
  digitalWrite(L_B_IB, HIGH); 
  //motors RIGHT
  digitalWrite(R_A_IA, HIGH);
  digitalWrite(R_A_IB, LOW);

  digitalWrite(led3, HIGH);  //включаем светодиоды  
}

void go_right(){
  //motors LEFT
  digitalWrite(L_B_IA, LOW);  
  digitalWrite(L_B_IB, HIGH); 
  //motors RIGHT
  digitalWrite(R_A_IA, LOW);
  digitalWrite(R_A_IB, HIGH);
}

void go_left(){
  //motors LEFT
  digitalWrite(L_B_IA, HIGH);  
  digitalWrite(L_B_IB, LOW); 
  //motors RIGHT
  digitalWrite(R_A_IA, HIGH);
  digitalWrite(R_A_IB, LOW);
}

void stop_robot(){
  //motors LEFT
  digitalWrite(L_B_IA, LOW);  
  digitalWrite(L_B_IB, LOW); 
  //motors RIGHT
  digitalWrite(R_A_IA, LOW);
  digitalWrite(R_A_IB, LOW);

  digitalWrite(led2, HIGH);  //включаем светодиоды  
}

void loop()
{
//работа таймера
   if (timer>0)  //работа таймера поворота налево
    {  
      timer--;
    }   
    
 //обработчик кнопки
   ButStat=digitalRead(But);
   if (!ButStat)
  {
    delay(50);
    ButStat=digitalRead(But);
    if (!ButStat)
    {
      if (stat==600) //если стоим
      {
        stat=100;    //то поехали
      }
      else
      {
        stat=600;    //иначе остановим
        timer=0;
      }      
    }
   }
   
//измеряем расстояние
   dist_cm = ultrasonic.Ranging(CM);

//выключаем светодиоды
   digitalWrite(led1, LOW);
   digitalWrite(led2, LOW);
   digitalWrite(led3, LOW);
   
//состояния
   if (stat==100)  //движение вперёд
   {
     if ((dist_cm+dist_old)/2<=distmin)
     {
       timer=UstStop;
       stat=601;   //стоп перед движением назад
     }
     else
     {
      go_forward();
      timerGo++; 
     }
   }
    
   if (stat==200)  //движение назад
   {
      go_back();
   }
   
   if (stat==201)  //движение назад для разворота
   {
      if (timerGo>0) //если было движение вперёд
        {
         go_back();   //то двигаемся
         if (timer<=0)
         {
           stat=500;
         }
        }
        else        //иначе, разворот
        {
          timer=0;
          stat=500;
        }
   }
   
   if (stat==300)  //движение влево
   {
      go_left();
   }
   
   if (stat==301)  //разворот влево
   {
      go_left();
      if (timer<=0)
     {
       timer=UstStop;
       stat=602;
     }
   }
   
   if (stat==400)  //движение вправо
   {
      go_right(); 
   }   
   
   if (stat==401)  //разворот вправо
   {
      go_right();
      if (timer<=0)
     {
       timer=UstStop;
       stat=602;
     }
   }
   
   if (stat==500)  //разворот
   {
      timer=UstRazvorot;
      timerGo=0;   //обнулим таймер движения
      if (rand()<RandMiddle)
      {
        stat=301; 
      }
      else
      {
        stat=401;
      }      
   }   
   
   if (stat==600)  //стоп
   {
      stop_robot();
   }  

   if (stat==601)  //стоп перед разворотом
    {
      stop_robot();
      if (timer<=0)
       {
          timer=UstBack;
          stat=201;
       }
    } 
    
   if (stat==602)  //стоп после разворота
    {
      stop_robot();
      if (timer<=0)
       {
        stat=100;
       }
    }   
    
    if (stat!=600)
    {
      digitalWrite(led1, HIGH);  //включаем светодиоды  
    }

    //пищалка
    if (stat!=600){                         //если не стоим
      if (stat==100){                       //если движение вперед
        durnote = durnotes[note];           //длительность ноты
        tone(beeper, melody[note],durnote); //проиграть ноту
        note++;                             //прибавить номер текущей ноты
        if (note==156){note=0;}              //если достигли конца, начать снова
        pause=pausenotes[note];
//        Serial.print("note=");
//        Serial.println(note);
      }
      else{                                 //если разворот
        tone(beeper, herz, 10);             //играть сигнал
        pause=100;}
    }
    
//    Serial.println(stat);      
//    Serial.println(timer);   
//    Serial.println((dist_cm+dist_old)/2);
    dist_old=dist_cm;    
  
    delay(pause);
}
