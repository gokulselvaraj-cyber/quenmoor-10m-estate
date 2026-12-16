      * ==================================================================
      * COPYBOOK : TARL07AH - IBERIA1LIABILITY TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARL07AH.
           05  TARL-REC-TYPE        PIC X(2).
           05  TARL-TARIFF-NO             PIC X(12).
           05  TARL-LIABILITY-REF         PIC X(12).
           05  TARL-EFFECTIVE-DATE        PIC 9(8).
           05  TARL-EFFECTIVE-DATE-R REDEFINES TARL-EFFECTIVE-DATE.
               10  TARL-YYYY  PIC 9(4).
               10  TARL-MM    PIC 99.
               10  TARL-DD    PIC 99.
           05  TARL-LIEN-FLAG             PIC X.
           05  TARL-PORT-OF-DISCHARGE     PIC X(5).
           05  TARL-UPDATED-TS            PIC X(26).
           05  TARL-CURRENCY-CODE         PIC X(3).
           05  TARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARL-VESSEL-NAME           PIC X(40).
           05  TARL-QUANTITY              PIC S9(9) COMP.
           05  TARL-EXPIRY-DATE           PIC 9(8).
           05  TARL-EXPIRY-DATE-R REDEFINES TARL-EXPIRY-DATE.
               10  TARL-YYYY  PIC 9(4).
               10  TARL-MM    PIC 99.
               10  TARL-DD    PIC 99.
           05  TARL-FILLER          PIC X(33).
