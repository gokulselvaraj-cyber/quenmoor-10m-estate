      * ==================================================================
      * COPYBOOK : LINI038I - IBERIA INLAND LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINI038I.
           05  LINI-REC-TYPE        PIC X(2).
           05  LINI-LINESLIP-NO           PIC X(12).
           05  LINI-INLAND-REF            PIC X(16).
           05  LINI-CONTACT-EMAIL         PIC X(80).
           05  LINI-PORT-OF-DISCHARGE     PIC X(5).
           05  LINI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINI-EXPIRY-DATE           PIC 9(8).
           05  LINI-EXPIRY-DATE-R REDEFINES LINI-EXPIRY-DATE.
               10  LINI-YYYY  PIC 9(4).
               10  LINI-MM    PIC 99.
               10  LINI-DD    PIC 99.
           05  LINI-QUANTITY              PIC S9(9) COMP.
           05  LINI-CREATED-BY            PIC X(12).
           05  LINI-BROKER-REF            PIC X(14).
           05  LINI-SETTLEMENT-DATE       PIC 9(8).
           05  LINI-SETTLEMENT-DATE-R REDEFINES LINI-SETTLEMENT-DATE.
               10  LINI-YYYY  PIC 9(4).
               10  LINI-MM    PIC 99.
               10  LINI-DD    PIC 99.
           05  LINI-INSURED-NAME          PIC X(60).
           05  LINI-CURRENCY-CODE         PIC X(3).
           05  LINI-UPDATED-TS            PIC X(26).
           05  LINI-FILLER          PIC X(34).
