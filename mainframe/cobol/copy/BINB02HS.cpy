      * ==================================================================
      * COPYBOOK : BINB02HS - NORDIC BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB02HS.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(10).
           05  BINB-LIEN-FLAG             PIC X.
           05  BINB-CANCELLED-FLAG        PIC X.
           05  BINB-REMARKS               PIC X(120).
           05  BINB-PORT-OF-DISCHARGE     PIC X(5).
           05  BINB-PORT-OF-LOADING       PIC X(5).
           05  BINB-TREATY-REF            PIC X(12).
           05  BINB-CARGO-CLASS           PIC X(4).
           05  BINB-INSURED-NAME          PIC X(60).
           05  BINB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINB-EXPIRY-DATE           PIC 9(8).
           05  BINB-EXPIRY-DATE-R REDEFINES BINB-EXPIRY-DATE.
               10  BINB-YYYY  PIC 9(4).
               10  BINB-MM    PIC 99.
               10  BINB-DD    PIC 99.
           05  BINB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINB-COUNTRY-CODE          PIC X(2).
           05  BINB-FILLER          PIC X(32).
