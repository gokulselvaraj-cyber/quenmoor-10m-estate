      * ==================================================================
      * COPYBOOK : CURH039F - IBERIA HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH039F.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(12).
           05  CURH-PORT-OF-LOADING       PIC X(5).
           05  CURH-UPDATED-TS            PIC X(26).
           05  CURH-EFFECTIVE-DATE        PIC 9(8).
           05  CURH-EFFECTIVE-DATE-R REDEFINES CURH-EFFECTIVE-DATE.
               10  CURH-YYYY  PIC 9(4).
               10  CURH-MM    PIC 99.
               10  CURH-DD    PIC 99.
           05  CURH-PORT-OF-DISCHARGE     PIC X(5).
           05  CURH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURH-CURRENCY-CODE         PIC X(3).
           05  CURH-INSURED-NAME          PIC X(60).
           05  CURH-CREATED-BY            PIC X(12).
           05  CURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURH-VOYAGE-REF            PIC X(16).
           05  CURH-FILLER          PIC X(19).
