// FeedScheduler.h
#ifndef FEED_SCHEDULER_H
#define FEED_SCHEDULER_H

class FeedScheduler {
public:
  FeedScheduler();
  void addFeedingTime(int hour, int minute);
  bool checkFeedingTime(int currentHour, int currentMinute);
  void getNextFeedingTime(int currentHour, int currentMinute, int &nextHour, int &nextMinute);
  
private:
  static const int MAX_FEEDING_TIMES = 4;
  int feedingHours[MAX_FEEDING_TIMES];
  int feedingMinutes[MAX_FEEDING_TIMES];
  int numFeedingTimes;
  bool fedToday[MAX_FEEDING_TIMES];
};

#endif
