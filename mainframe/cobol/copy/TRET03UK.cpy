      * ==================================================================
      * COPYBOOK : TRET03UK - GULF TRANSIT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRET03UK.
           05  TRET-REC-TYPE        PIC X(2).
           05  TRET-TREATY-NO             PIC X(12).
           05  TRET-TRANSIT-REF           PIC X(12).
           05  TRET-CREATED-TS            PIC X(26).
           05  TRET-COUNTRY-CODE          PIC X(2).
           05  TRET-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TRET-CARGO-CLASS           PIC X(4).
           05  TRET-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRET-REMARKS               PIC X(120).
           05  TRET-SETTLEMENT-DATE       PIC 9(8).
           05  TRET-SETTLEMENT-DATE-R REDEFINES TRET-SETTLEMENT-DATE.
               10  TRET-YYYY  PIC 9(4).
               10  TRET-MM    PIC 99.
               10  TRET-DD    PIC 99.
           05  TRET-CANCELLED-FLAG        PIC X.
           05  TRET-EXPIRY-DATE           PIC 9(8).
           05  TRET-EXPIRY-DATE-R REDEFINES TRET-EXPIRY-DATE.
               10  TRET-YYYY  PIC 9(4).
               10  TRET-MM    PIC 99.
               10  TRET-DD    PIC 99.
           05  TRET-UPDATED-TS            PIC X(26).
           05  TRET-PORT-OF-LOADING       PIC X(5).
           05  TRET-FILLER          PIC X(36).
