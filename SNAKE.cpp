#include<SFML/Graphics.hpp>
#include<iostream>
#include<ctime>
#include<cstdlib>
#include<SFML/Audio.hpp>


int main()
{
   

        srand(time(0));
        const int CELL=30;
        const int  COLS=20;
        const int ROWS=20;
        const int W=COLS *CELL;
        const int H=ROWS*CELL;
        unsigned int score=0;
      sf::RenderWindow window(sf::VideoMode({(unsigned int)W,(unsigned int)H}),"TANUJ");
      window.setFramerateLimit(60);
      sf::Texture snaketex;
      if(!snaketex.loadFromFile("snake.png"))
      {
        return -1;
      }
         
      sf::Sprite head1(snaketex);
      head1.setTextureRect(sf::IntRect({0,0},{42,42}));
      head1.setOrigin({21.f,21.f});
      head1.setScale({CELL/42.f,CELL/42.f});
      head1.setColor(sf::Color(220,220,220));
    
      sf::Sprite body(snaketex);
      body.setTextureRect(sf::IntRect({84,84},{42,42}));
      body.setOrigin({21.f,21.f});
      body.setScale({CELL/42.f,CELL/42.f});
       body.setColor(sf::Color(220,220,220));
   sf::Sprite bodyCorner(snaketex);
   bodyCorner.setTextureRect(sf::IntRect({42, 42}, {42, 42})); 
bodyCorner.setOrigin({21.f, 21.f});
bodyCorner.setScale({CELL / 42.f, CELL / 42.f}); 
bodyCorner.setColor(sf::Color(220,220,220));
    sf::Sprite tailSpr(snaketex);
tailSpr.setTextureRect(sf::IntRect({42, 84}, {42, 42}));
tailSpr.setOrigin({21.f, 21.f});
tailSpr.setScale({CELL / 42.f, CELL / 42.f});
tailSpr.setColor(sf::Color(220,220,220));

       sf::Texture app;
       if(!app.loadFromFile("Textures.png"))
       {
        return -1;
       }

       sf::Sprite green1 (app);
       green1.setTextureRect(sf::IntRect({1536,0},{384,384}));
       green1.setScale({CELL/384.f,CELL/384.f});
       
       sf::Sprite green2 (app);
       green2.setTextureRect(sf::IntRect({1536,384},{384,384}));
       green2.setScale({CELL/384.f,CELL/384.f});
       

   

       sf::Sprite appspr(app);

       appspr.setTextureRect(sf::IntRect({1152,0},{384,384}));
       appspr.setScale({0.08,0.08});
      sf::SoundBuffer apple;
      if(!apple.loadFromFile("apple_bite.ogg"))
      {
        return -1;
      }
      sf::Sound apples(apple);

      bool playing=false;


      sf::Music music;
      if(!music.openFromFile("snakecharmer.mp3"))
      {
        return -1;
      }
      music.setLooping(true);
      music.setVolume(80);
      music.play();


      sf::SoundBuffer losmus;
      if(!losmus.loadFromFile("C:/Users/Acer/Downloads/lose.wav"))
      {
         return -1;
      }  
      sf::Sound lose1(losmus);


      sf::SoundBuffer winmus;
      if(!winmus.loadFromFile("C:/Users/Acer/Downloads/win.wav"))
      {
         return -1;
      }  
      sf::Sound win1(winmus);

  sf::Texture start;
  if(!start.loadFromFile("StartScreen.png"))
  {
    return -1;
  }
   sf::Sprite sprstart(start);
   sprstart.setScale({600.f/start.getSize().x,600.f/start.getSize().y});

      sf::Texture lose;
      if(!lose.loadFromFile("LoseScreen.png"))
      {
        return -1;
      }
      sf::Sprite sprlose(lose);
      sprlose.setScale({600.f/lose.getSize().x,600.f/lose.getSize().y});

      sf::Texture win;
      if(!win.loadFromFile("WinScreen.png"))
      {
        return -1;
      }
      sf::Sprite sprwin(win);
      sprwin.setScale({600.f/win.getSize().x,600.f/win.getSize().y});
      sf::Vector2i dir={0,1};
     sf::Vector2i nextdir={0,1};

       sf::Vector2i treat ={rand()%COLS,rand()%ROWS};
        std::vector<sf::Vector2i>snake;
        snake.push_back({10,10});
         snake.push_back({9,10});
          snake.push_back({8,10});

         sf::Clock clock;
         float timer=0;
         float dela=0.15;
         bool gameOver=false;
         bool gameStart=false;
         bool started=false;

         bool winn=false;
         bool losee=false;

         bool endStarted=false;
         sf::Clock endClock;
   
 
      while(window.isOpen())
      {
        while(const std::optional event=window.pollEvent()){
            
            if(event->is<sf::Event::Closed>()) window.close();
          }
            if(!started)
         {
             if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P))
           {
          started=true;
          clock.restart();
          
            }
            window.clear();
          window.draw(sprstart);
           window.display();
           continue;
         }
        
          if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)&&dir.y!=1)nextdir={0,-1};
          if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)&&dir.y!=-1)nextdir={0,1};
          if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)&&dir.x!=1)nextdir={-1,0};
          if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)&&dir.x!=-1)nextdir={1,0};
             timer+=clock.restart().asSeconds();
               if(!gameOver && !winn && timer>=dela)

               {
                timer=0;
                dir=nextdir;
                 
                 sf::Vector2i newhead=snake[0]+dir;

                 if(newhead.x<0||newhead.x>=COLS ||newhead.y<0||newhead.y>=ROWS)
                 {
                  gameOver=true;
                 }
                 else{
                     for(int i=0;i<snake.size();i++)
                     {
                              if(newhead==snake[i])
                              {
                                gameOver=true;
                                break;
                              }
                     }
                 }

                      
                 if(!gameOver)
                 {
                  snake.insert(snake.begin(),newhead);
                  if(newhead==treat)
                  {
                     score+=10;
                     apples.play();
                     apples.setVolume(90);
                    treat={rand()%COLS,rand()%ROWS};
                    if(score>=200)  winn=true;
                    }
                  else
                    snake.pop_back();
                 }
                
               }
          window.clear(sf::Color::Black);
          if(gameOver && !winn )
          {
            window.draw(sprlose);
            if(music.getStatus()==sf::Music::Status::Playing)
            {
              music.pause();

            }
           
            if(!playing)
        {
               lose1.play();
               playing=true;
              
            }
              if(!endStarted)
            {
              endClock.restart();
              endStarted=true;
            }
              if(endStarted && endClock.getElapsedTime().asSeconds()>=5)
               {
                window.close();
               }
            
          }
          else if(winn)
          {
               window.draw(sprwin);
                if(music.getStatus()==sf::Music::Status::Playing)
            {
              music.pause();
            }
            if(!playing)
        {
               win1.play();
               playing=true;
            }
            if(!endStarted)
            {
              endClock.restart();
              endStarted=true;
            }
              if(endStarted && endClock.getElapsedTime().asSeconds()>=5)
               {
                window.close();
               }
               
          }
          else{

             for(int x=0;x<ROWS;x++)
          {
            for(int y=0;y<COLS;y++)
            {
              if((x+y)%2==0 )
              {
                green1.setPosition({(float)x*CELL,(float)y*CELL});
                window.draw(green1);
              }
              else{
                green2.setPosition({(float)x*CELL,(float)y*CELL});
                window.draw(green2);
              }
            }
          }
            appspr.setPosition({(float)treat.x*CELL+2,(float)treat.y*CELL+2});
            window.draw(appspr);

            for(int i=0;i<snake.size();i++)
            {

               float px=snake[i].x*CELL+CELL/2.f;
               float py=snake[i].y*CELL+CELL/2.f;

              if(i==0)
              {
                head1.setPosition({px,py});
                
                if(dir.y==1)
                {
                  head1.setRotation(sf::degrees(0));
                }
                 else if(dir.x==-1)
                {
                  head1.setRotation(sf::degrees(90));
                }
                 else if(dir.y==-1)
                {
                  head1.setRotation(sf::degrees(180));
                  
                }
                 if(dir.x==1)
                {
                  head1.setRotation(sf::degrees(270));
                  
                }
                window.draw(head1);
                
              }
              else if(i==snake.size()-1)
              {
              tailSpr.setPosition({px,py});
              sf::Vector2i d=snake[i]-snake[i-1];
              if(d.y == 1) tailSpr.setRotation(sf::degrees(0));
              if(d.x == -1) tailSpr.setRotation(sf::degrees(90));
              if(d.y == -1) tailSpr.setRotation(sf::degrees(180));
              if(d.x == 1) tailSpr.setRotation(sf::degrees(270));
               window.draw(tailSpr);
    
            }
            else{
              sf::Vector2i prev=snake[i-1];
              sf::Vector2i next=snake[i+1];
              sf::Vector2i curr= snake[i];
              sf::Vector2i in =curr-prev;
              sf::Vector2i out=next-curr;

              if(in==out)
              {
                body.setPosition({px,py});
                body.setRotation(sf::degrees(in.x!=0 ?90:0));
                window.draw(body);

              }
              else{
                
                bodyCorner.setPosition({px,py});
                  sf::Vector2i toPrev = prev - curr;
                   sf::Vector2i toNext = next - curr;

                       bool up    = toPrev.y == -1 || toNext.y == -1;
        bool down  = toPrev.y ==  1 || toNext.y ==  1;
         bool left  = toPrev.x == -1 || toNext.x == -1;
         bool right = toPrev.x ==  1 || toNext.x ==  1;

         if      (up && right)   bodyCorner.setRotation(sf::degrees(0));
        else if (right && down) bodyCorner.setRotation(sf::degrees(90));
        else if (down && left)  bodyCorner.setRotation(sf::degrees(180));
         else if (left && up)    bodyCorner.setRotation(sf::degrees(270));
                
                window .draw(bodyCorner);
              }
            }
          }
        }
           window.display();
      }
   return 0; 
}
 

