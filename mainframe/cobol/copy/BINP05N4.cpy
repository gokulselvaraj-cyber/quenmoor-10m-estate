      * ==================================================================
      * COPYBOOK : BINP05N4 - APAC1PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP05N4.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(16).
           05  BINP-SETTLEMENT-DATE       PIC 9(8).
           05  BINP-SETTLEMENT-DATE-R REDEFINES BINP-SETTLEMENT-DATE.
               10  BINP-YYYY  PIC 9(4).
               10  BINP-MM    PIC 99.
               10  BINP-DD    PIC 99.
           05  BINP-EXPIRY-DATE           PIC 9(8).
           05  BINP-EXPIRY-DATE-R REDEFINES BINP-EXPIRY-DATE.
               10  BINP-YYYY  PIC 9(4).
               10  BINP-MM    PIC 99.
               10  BINP-DD    PIC 99.
           05  BINP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINP-CREATED-BY            PIC X(12).
           05  BINP-COUNTRY-CODE          PIC X(2).
           05  BINP-TREATY-REF            PIC X(12).
           05  BINP-PORT-OF-DISCHARGE     PIC X(5).
           05  BINP-CREATED-TS            PIC X(26).
           05  BINP-FILLER          PIC X(32).
