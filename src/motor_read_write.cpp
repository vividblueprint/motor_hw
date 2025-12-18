#include "ros/ros.h"
#include "transmit.h"

#define MAX_MOTOR_NUM 22

YKSMotorData Sendcmdzero_[MAX_MOTOR_NUM] = {};
YKSMotorData Sendcmd_[MAX_MOTOR_NUM] = {};

int main(int argc, char** argv)
{
    ros::init(argc, argv, "multi_motor_joy_node");
    ros::NodeHandle nh;
    
    int ec_slavecount = EtherCAT_Init("enp2s0");
    std::cout << "Initializing EtherCAT..." << std::endl;
    if (ec_slavecount <= 0)
    {
        std::cout << "EtherCAT initialization failed!" << std::endl;
        return false;
    }

    ros::Rate loop_rate(100);

    int motor_id = 21;
    float target_pos = 0.0f;
    const float kp = 10.0f;
    const float kd = 10.0f;

    EtherCAT_Send_Command_New(Sendcmdzero_);
    EtherCAT_Get_State_New();

    while (ros::ok())
    {
        EtherCAT_Get_State_New();
        for (int i = 0; i < MAX_MOTOR_NUM; ++i) printf("M[%d] : %.2f ", i, motorDate_recv[i].pos_);
        printf("\n");

        for (int i = 0; i < MAX_MOTOR_NUM; ++i)
        {
            Sendcmd_[i].kp_ = kp;
            Sendcmd_[i].kd_ = kd;
            Sendcmd_[i].pos_des_ = target_pos; // target position
        }

        EtherCAT_Send_Command_New(Sendcmd_);

        ros::spinOnce();
        loop_rate.sleep();
    }

    return 0;
}