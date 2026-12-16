      * ==================================================================
      * COPYBOOK : DEPO06S9 - NORDIC1OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO06S9.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(16).
           05  DEPO-PORT-OF-LOADING       PIC X(5).
           05  DEPO-BROKER-REF            PIC X(14).
           05  DEPO-CREATED-BY            PIC X(12).
           05  DEPO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPO-EFFECTIVE-DATE        PIC 9(8).
           05  DEPO-EFFECTIVE-DATE-R REDEFINES DEPO-EFFECTIVE-DATE.
               10  DEPO-YYYY  PIC 9(4).
               10  DEPO-MM    PIC 99.
               10  DEPO-DD    PIC 99.
           05  DEPO-QUANTITY              PIC S9(9) COMP.
           05  DEPO-CREATED-TS            PIC X(26).
           05  DEPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPO-TREATY-REF            PIC X(12).
           05  DEPO-EXPIRY-DATE           PIC 9(8).
           05  DEPO-EXPIRY-DATE-R REDEFINES DEPO-EXPIRY-DATE.
               10  DEPO-YYYY  PIC 9(4).
               10  DEPO-MM    PIC 99.
               10  DEPO-DD    PIC 99.
           05  DEPO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPO-REMARKS               PIC X(120).
           05  DEPO-FILLER          PIC X(25).
