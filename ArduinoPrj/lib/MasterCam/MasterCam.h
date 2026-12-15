#ifndef MASTERCAM_H
#define MASTERCAM_H

    class MasterCam
    {
        public:
            MasterCam(unsigned int period, unsigned int incr); // constructor
            void Update(void);
            void Reset(void);
            unsigned int GetActualValue(void);

        private:
            unsigned int maxVal;
            unsigned int samplesTot;
            unsigned int camPeriod;
            unsigned int incrsPerSample;

            unsigned int counter;
    };

#endif
