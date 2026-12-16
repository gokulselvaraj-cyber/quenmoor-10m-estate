      * ==================================================================
      * COPYBOOK : CURT02ZF - IBERIA TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT02ZF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(10).
           05  CURT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURT-COUNTRY-CODE          PIC X(2).
           05  CURT-TREATY-REF            PIC X(12).
           05  CURT-CANCELLED-FLAG        PIC X.
           05  CURT-PORT-OF-DISCHARGE     PIC X(5).
           05  CURT-UPDATED-TS            PIC X(26).
           05  CURT-EFFECTIVE-DATE        PIC 9(8).
           05  CURT-EFFECTIVE-DATE-R REDEFINES CURT-EFFECTIVE-DATE.
               10  CURT-YYYY  PIC 9(4).
               10  CURT-MM    PIC 99.
               10  CURT-DD    PIC 99.
           05  CURT-CARGO-CLASS           PIC X(4).
           05  CURT-PORT-OF-LOADING       PIC X(5).
           05  CURT-FILLER          PIC X(19).
