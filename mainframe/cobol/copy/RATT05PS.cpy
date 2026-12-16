      * ==================================================================
      * COPYBOOK : RATT05PS - APAC1TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT05PS.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(16).
           05  RATT-CANCELLED-FLAG        PIC X.
           05  RATT-PORT-OF-DISCHARGE     PIC X(5).
           05  RATT-CONTACT-EMAIL         PIC X(80).
           05  RATT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATT-REMARKS               PIC X(120).
           05  RATT-PERIL-CODE            PIC X(4).
           05  RATT-CURRENCY-CODE         PIC X(3).
           05  RATT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATT-QUANTITY              PIC S9(9) COMP.
           05  RATT-UPDATED-TS            PIC X(26).
           05  RATT-LIEN-FLAG             PIC X.
           05  RATT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATT-FILLER          PIC X(32).
