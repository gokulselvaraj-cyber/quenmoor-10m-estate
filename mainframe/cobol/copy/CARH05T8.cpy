      * ==================================================================
      * COPYBOOK : CARH05T8 - APAC1HULL CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARH05T8.
           05  CARH-REC-TYPE        PIC X(2).
           05  CARH-CARRIER-NO            PIC X(12).
           05  CARH-HULL-REF              PIC X(16).
           05  CARH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARH-QUANTITY              PIC S9(9) COMP.
           05  CARH-LINE-COUNT            PIC S9(9) COMP.
           05  CARH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARH-CONTACT-EMAIL         PIC X(80).
           05  CARH-PORT-OF-DISCHARGE     PIC X(5).
           05  CARH-CANCELLED-FLAG        PIC X.
           05  CARH-PERIL-CODE            PIC X(4).
           05  CARH-EXPIRY-DATE           PIC 9(8).
           05  CARH-EXPIRY-DATE-R REDEFINES CARH-EXPIRY-DATE.
               10  CARH-YYYY  PIC 9(4).
               10  CARH-MM    PIC 99.
               10  CARH-DD    PIC 99.
           05  CARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARH-FILLER          PIC X(36).
