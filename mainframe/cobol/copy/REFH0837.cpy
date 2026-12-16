      * ==================================================================
      * COPYBOOK : REFH0837 - GULF1HULL REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFH0837.
           05  REFH-REC-TYPE        PIC X(2).
           05  REFH-REFERRAL-NO           PIC X(12).
           05  REFH-HULL-REF              PIC X(12).
           05  REFH-QUANTITY              PIC S9(9) COMP.
           05  REFH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFH-LINE-COUNT            PIC S9(9) COMP.
           05  REFH-APPROVED-FLAG         PIC X.
           05  REFH-VOYAGE-REF            PIC X(16).
           05  REFH-PORT-OF-DISCHARGE     PIC X(5).
           05  REFH-REMARKS               PIC X(120).
           05  REFH-UPDATED-TS            PIC X(26).
           05  REFH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFH-FILLER          PIC X(35).
