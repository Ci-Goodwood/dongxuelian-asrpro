#include "asr.h"
extern "C"{ void * __dso_handle = 0 ;}
#include "setup.h"
#include "myLib/asr_event.h"
#include "myLib/asr_servo.h"

uint32_t snid;
void ASR_CODE();

//{speak:小蝶-清新女声,vol:10,speed:10,platform:haohaodada}
//{playid:10001,voice:}

//================= 舵机参数（按实际机械结构微调） =================
// PB5 = 引脚13（与视频教程接线一致：信号线接PB5）
#define SERVO_PIN     13
#define ANGLE_NEUTRAL 90    // 中位（不碰开关）
#define ANGLE_ON      65    // 开灯：从中位转25°压向开关“开”一侧
#define ANGLE_OFF     115   // 关灯：从中位转25°压向开关“关”一侧
#define PRESS_MS      1000  // 按压保持时间
//==================================================================

Servo servo_light;

void servo_press(int angle){
  servo_light.attach(SERVO_PIN);
  servo_light.write(angle);
  delay(PRESS_MS);
  servo_light.write(ANGLE_NEUTRAL);
  delay(200);
}

//识别到命令词后执行（回复语音由系统自动播报，可打断当前播放）
void ASR_CODE(){
  if(snid == 1){          //开灯
    servo_press(ANGLE_ON);
    exit_wakeup_deal(0);  //马上退出唤醒，防止误触发
  }
  if(snid == 2){          //关灯
    servo_press(ANGLE_OFF);
    exit_wakeup_deal(0);
  }
  if(snid == 3){          //唱歌：保持唤醒3分钟（覆盖整首歌），期间可直接说“停止唱歌”
    enter_wakeup(180000);
  }
  if(snid == 4){          //停止唱歌：手动停播歌曲并插播停止语音（词条表已取消自动回复）
    prompt_stop_play();
    prompt_play_by_voice_id(4, NULL, true);
    exit_wakeup_deal(0);
  }
}

void hardware_init(){
  vol_set(4);
  servo_light.attach(SERVO_PIN);
  servo_light.write(ANGLE_NEUTRAL);
  vTaskDelete(NULL);
}

void setup()
{
  //{ID:0,keyword:"唤醒词",ASR:"东雪莲",ASRTO:"我在"}
  //{ID:1,keyword:"命令词",ASR:"开灯",ASRTO:"好的，灯光已打开"}
  //{ID:2,keyword:"命令词",ASR:"关灯",ASRTO:"好的，灯光已关闭"}
  //{ID:3,keyword:"命令词",ASR:"唱歌",ASRTO:"给你唱一首歌"}
  //{ID:4,keyword:"命令词",ASR:"停止唱歌",ASRTO:"好的，不唱了"}
  set_state_enter_wakeup(15000);
}