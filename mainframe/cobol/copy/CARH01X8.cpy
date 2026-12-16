      * ==================================================================
      * COPYBOOK : CARH01X8 - AMER HULL CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARH01X8.
           05  CARH-REC-TYPE        PIC X(2).
           05  CARH-CARRIER-NO            PIC X(12).
           05  CARH-HULL-REF              PIC X(12).
           05  CARH-PORT-OF-DISCHARGE     PIC X(5).
           05  CARH-TREATY-REF            PIC X(12).
           05  CARH-INSURED-NAME          PIC X(60).
           05  CARH-BROKER-REF            PIC X(14).
           05  CARH-EXPIRY-DATE           PIC 9(8).
           05  CARH-EXPIRY-DATE-R REDEFINES CARH-EXPIRY-DATE.
               10  CARH-YYYY  PIC 9(4).
               10  CARH-MM    PIC 99.
               10  CARH-DD    PIC 99.
           05  CARH-COUNTRY-CODE          PIC X(2).
           05  CARH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARH-CANCELLED-FLAG        PIC X.
           05  CARH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARH-FILLER          PIC X(36).
