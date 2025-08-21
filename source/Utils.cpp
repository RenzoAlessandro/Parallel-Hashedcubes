#include <iostream>

std::string time_now(){
  std::chrono::time_point< std::chrono::system_clock > now = std::chrono::system_clock::now();
  auto duration = now.time_since_epoch();

  /* UTC: -3:00 = 24 - 3 = 21 */
  //typedef std::chrono::duration< int, std::ratio_multiply< std::chrono::hours::period, std::ratio< 21 > >::type > Days;

  auto hours = std::chrono::duration_cast< std::chrono::hours >( duration );
  duration -= hours;

  auto minutes = std::chrono::duration_cast< std::chrono::minutes >( duration );
  duration -= minutes;

  auto seconds = std::chrono::duration_cast< std::chrono::seconds >( duration );
  duration -= seconds;

  auto milliseconds = std::chrono::duration_cast< std::chrono::milliseconds >( duration );
  duration -= milliseconds;

  time_t theTime = time(NULL);
  struct tm *aTime = localtime(&theTime);

  std::string result_time = std::to_string(aTime->tm_hour) + ":" + std::to_string(minutes.count()) + ":" + std::to_string(seconds.count()) + "." + std::to_string(milliseconds.count());

  return result_time;
}


std::string resta_tiempos(std::chrono::time_point<std::chrono::high_resolution_clock> start, 
                          std::chrono::time_point<std::chrono::high_resolution_clock> end){
  long long duration = std::chrono::duration_cast<std::chrono::seconds>(end - start).count();
  return std::to_string(duration);
}

