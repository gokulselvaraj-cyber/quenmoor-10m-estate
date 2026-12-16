      * ==================================================================
      * COPYBOOK : HOLT02MB - NORDIC TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT02MB.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(12).
           05  HOLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLT-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLT-COUNTRY-CODE          PIC X(2).
           05  HOLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLT-LIEN-FLAG             PIC X.
           05  HOLT-APPROVED-FLAG         PIC X.
           05  HOLT-VOYAGE-REF            PIC X(16).
           05  HOLT-EFFECTIVE-DATE        PIC 9(8).
           05  HOLT-EFFECTIVE-DATE-R REDEFINES HOLT-EFFECTIVE-DATE.
               10  HOLT-YYYY  PIC 9(4).
               10  HOLT-MM    PIC 99.
               10  HOLT-DD    PIC 99.
           05  HOLT-CONTACT-EMAIL         PIC X(80).
           05  HOLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLT-CREATED-TS            PIC X(26).
           05  HOLT-SETTLEMENT-DATE       PIC 9(8).
           05  HOLT-SETTLEMENT-DATE-R REDEFINES HOLT-SETTLEMENT-DATE.
               10  HOLT-YYYY  PIC 9(4).
               10  HOLT-MM    PIC 99.
               10  HOLT-DD    PIC 99.
           05  HOLT-FILLER          PIC X(27).
