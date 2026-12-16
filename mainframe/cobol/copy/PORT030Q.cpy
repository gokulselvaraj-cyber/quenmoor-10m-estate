      * ==================================================================
      * COPYBOOK : PORT030Q - IBERIA TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT030Q.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(10).
           05  PORT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORT-EFFECTIVE-DATE        PIC 9(8).
           05  PORT-EFFECTIVE-DATE-R REDEFINES PORT-EFFECTIVE-DATE.
               10  PORT-YYYY  PIC 9(4).
               10  PORT-MM    PIC 99.
               10  PORT-DD    PIC 99.
           05  PORT-PORT-OF-LOADING       PIC X(5).
           05  PORT-INSURED-NAME          PIC X(60).
           05  PORT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORT-EXPIRY-DATE           PIC 9(8).
           05  PORT-EXPIRY-DATE-R REDEFINES PORT-EXPIRY-DATE.
               10  PORT-YYYY  PIC 9(4).
               10  PORT-MM    PIC 99.
               10  PORT-DD    PIC 99.
           05  PORT-TREATY-REF            PIC X(12).
           05  PORT-CREATED-TS            PIC X(26).
           05  PORT-LIEN-FLAG             PIC X.
           05  PORT-SETTLEMENT-DATE       PIC 9(8).
           05  PORT-SETTLEMENT-DATE-R REDEFINES PORT-SETTLEMENT-DATE.
               10  PORT-YYYY  PIC 9(4).
               10  PORT-MM    PIC 99.
               10  PORT-DD    PIC 99.
           05  PORT-QUANTITY              PIC S9(9) COMP.
           05  PORT-FILLER          PIC X(18).
