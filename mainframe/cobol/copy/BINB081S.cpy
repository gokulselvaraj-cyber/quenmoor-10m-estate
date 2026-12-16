      * ==================================================================
      * COPYBOOK : BINB081S - GULF1BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB081S.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(10).
           05  BINB-LINE-COUNT            PIC S9(9) COMP.
           05  BINB-PORT-OF-LOADING       PIC X(5).
           05  BINB-UPDATED-TS            PIC X(26).
           05  BINB-SURVEYOR-REF          PIC X(12).
           05  BINB-SETTLEMENT-DATE       PIC 9(8).
           05  BINB-SETTLEMENT-DATE-R REDEFINES BINB-SETTLEMENT-DATE.
               10  BINB-YYYY  PIC 9(4).
               10  BINB-MM    PIC 99.
               10  BINB-DD    PIC 99.
           05  BINB-LIEN-FLAG             PIC X.
           05  BINB-EXPIRY-DATE           PIC 9(8).
           05  BINB-EXPIRY-DATE-R REDEFINES BINB-EXPIRY-DATE.
               10  BINB-YYYY  PIC 9(4).
               10  BINB-MM    PIC 99.
               10  BINB-DD    PIC 99.
           05  BINB-INSURED-NAME          PIC X(60).
           05  BINB-FILLER          PIC X(32).
