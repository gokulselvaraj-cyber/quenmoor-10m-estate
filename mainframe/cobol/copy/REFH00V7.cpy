      * ==================================================================
      * COPYBOOK : REFH00V7 - EMEA HULL REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFH00V7.
           05  REFH-REC-TYPE        PIC X(2).
           05  REFH-REFERRAL-NO           PIC X(12).
           05  REFH-HULL-REF              PIC X(10).
           05  REFH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFH-PRIORITY              PIC S9(9) COMP.
           05  REFH-REMARKS               PIC X(120).
           05  REFH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFH-COUNTRY-CODE          PIC X(2).
           05  REFH-BROKER-REF            PIC X(14).
           05  REFH-CANCELLED-FLAG        PIC X.
           05  REFH-CREATED-TS            PIC X(26).
           05  REFH-FILLER          PIC X(35).
