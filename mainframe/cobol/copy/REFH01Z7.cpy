      * ==================================================================
      * COPYBOOK : REFH01Z7 - AMER HULL REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFH01Z7.
           05  REFH-REC-TYPE        PIC X(2).
           05  REFH-REFERRAL-NO           PIC X(12).
           05  REFH-HULL-REF              PIC X(16).
           05  REFH-VOYAGE-REF            PIC X(16).
           05  REFH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFH-CREATED-TS            PIC X(26).
           05  REFH-LINE-COUNT            PIC S9(9) COMP.
           05  REFH-SETTLEMENT-DATE       PIC 9(8).
           05  REFH-SETTLEMENT-DATE-R REDEFINES REFH-SETTLEMENT-DATE.
               10  REFH-YYYY  PIC 9(4).
               10  REFH-MM    PIC 99.
               10  REFH-DD    PIC 99.
           05  REFH-LIEN-FLAG             PIC X.
           05  REFH-EFFECTIVE-DATE        PIC 9(8).
           05  REFH-EFFECTIVE-DATE-R REDEFINES REFH-EFFECTIVE-DATE.
               10  REFH-YYYY  PIC 9(4).
               10  REFH-MM    PIC 99.
               10  REFH-DD    PIC 99.
           05  REFH-REMARKS               PIC X(120).
           05  REFH-PORT-OF-DISCHARGE     PIC X(5).
           05  REFH-CANCELLED-FLAG        PIC X.
           05  REFH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFH-PORT-OF-LOADING       PIC X(5).
           05  REFH-FILLER          PIC X(35).
