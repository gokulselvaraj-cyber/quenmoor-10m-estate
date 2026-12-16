      * ==================================================================
      * COPYBOOK : CESP08A7 - GULF1PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP08A7.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(16).
           05  CESP-BROKER-REF            PIC X(14).
           05  CESP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESP-CANCELLED-FLAG        PIC X.
           05  CESP-CREATED-BY            PIC X(12).
           05  CESP-COUNTRY-CODE          PIC X(2).
           05  CESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESP-LINE-COUNT            PIC S9(9) COMP.
           05  CESP-PORT-OF-DISCHARGE     PIC X(5).
           05  CESP-INSURED-NAME          PIC X(60).
           05  CESP-EXPIRY-DATE           PIC 9(8).
           05  CESP-EXPIRY-DATE-R REDEFINES CESP-EXPIRY-DATE.
               10  CESP-YYYY  PIC 9(4).
               10  CESP-MM    PIC 99.
               10  CESP-DD    PIC 99.
           05  CESP-VESSEL-NAME           PIC X(40).
           05  CESP-APPROVED-FLAG         PIC X.
           05  CESP-FILLER          PIC X(23).
