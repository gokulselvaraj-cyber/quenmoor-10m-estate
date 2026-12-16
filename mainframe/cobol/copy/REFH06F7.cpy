      * ==================================================================
      * COPYBOOK : REFH06F7 - AMER1HULL REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFH06F7.
           05  REFH-REC-TYPE        PIC X(2).
           05  REFH-REFERRAL-NO           PIC X(12).
           05  REFH-HULL-REF              PIC X(12).
           05  REFH-REMARKS               PIC X(120).
           05  REFH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFH-COUNTRY-CODE          PIC X(2).
           05  REFH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFH-INSURED-NAME          PIC X(60).
           05  REFH-CURRENCY-CODE         PIC X(3).
           05  REFH-TREATY-REF            PIC X(12).
           05  REFH-LIEN-FLAG             PIC X.
           05  REFH-FILLER          PIC X(35).
