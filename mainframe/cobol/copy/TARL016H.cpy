      * ==================================================================
      * COPYBOOK : TARL016H - APAC LIABILITY TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARL016H.
           05  TARL-REC-TYPE        PIC X(2).
           05  TARL-TARIFF-NO             PIC X(12).
           05  TARL-LIABILITY-REF         PIC X(12).
           05  TARL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARL-COUNTRY-CODE          PIC X(2).
           05  TARL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARL-PRIORITY              PIC S9(9) COMP.
           05  TARL-EXPIRY-DATE           PIC 9(8).
           05  TARL-EXPIRY-DATE-R REDEFINES TARL-EXPIRY-DATE.
               10  TARL-YYYY  PIC 9(4).
               10  TARL-MM    PIC 99.
               10  TARL-DD    PIC 99.
           05  TARL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARL-BROKER-REF            PIC X(14).
           05  TARL-VESSEL-NAME           PIC X(40).
           05  TARL-CREATED-TS            PIC X(26).
           05  TARL-FILLER          PIC X(33).
