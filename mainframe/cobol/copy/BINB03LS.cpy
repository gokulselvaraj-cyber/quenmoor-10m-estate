      * ==================================================================
      * COPYBOOK : BINB03LS - GULF BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB03LS.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(16).
           05  BINB-APPROVED-FLAG         PIC X.
           05  BINB-LIEN-FLAG             PIC X.
           05  BINB-PERIL-CODE            PIC X(4).
           05  BINB-COUNTRY-CODE          PIC X(2).
           05  BINB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINB-CREATED-TS            PIC X(26).
           05  BINB-PORT-OF-DISCHARGE     PIC X(5).
           05  BINB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINB-CURRENCY-CODE         PIC X(3).
           05  BINB-PORT-OF-LOADING       PIC X(5).
           05  BINB-SETTLEMENT-DATE       PIC 9(8).
           05  BINB-SETTLEMENT-DATE-R REDEFINES BINB-SETTLEMENT-DATE.
               10  BINB-YYYY  PIC 9(4).
               10  BINB-MM    PIC 99.
               10  BINB-DD    PIC 99.
           05  BINB-PRIORITY              PIC S9(9) COMP.
           05  BINB-FILLER          PIC X(32).
