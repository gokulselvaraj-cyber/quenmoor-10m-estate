      * ==================================================================
      * COPYBOOK : DEPM04P9 - LEVANT MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM04P9.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(10).
           05  DEPM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPM-EFFECTIVE-DATE        PIC 9(8).
           05  DEPM-EFFECTIVE-DATE-R REDEFINES DEPM-EFFECTIVE-DATE.
               10  DEPM-YYYY  PIC 9(4).
               10  DEPM-MM    PIC 99.
               10  DEPM-DD    PIC 99.
           05  DEPM-INSURED-NAME          PIC X(60).
           05  DEPM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPM-VESSEL-NAME           PIC X(40).
           05  DEPM-CANCELLED-FLAG        PIC X.
           05  DEPM-COUNTRY-CODE          PIC X(2).
           05  DEPM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPM-EXPIRY-DATE           PIC 9(8).
           05  DEPM-EXPIRY-DATE-R REDEFINES DEPM-EXPIRY-DATE.
               10  DEPM-YYYY  PIC 9(4).
               10  DEPM-MM    PIC 99.
               10  DEPM-DD    PIC 99.
           05  DEPM-FILLER          PIC X(37).
