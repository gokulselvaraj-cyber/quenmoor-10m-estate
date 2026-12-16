      * ==================================================================
      * COPYBOOK : COVL0646 - AMER1LIABILITY COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVL0646.
           05  COVL-REC-TYPE        PIC X(2).
           05  COVL-COVERAGE-NO           PIC X(12).
           05  COVL-LIABILITY-REF         PIC X(10).
           05  COVL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVL-EXPIRY-DATE           PIC 9(8).
           05  COVL-EXPIRY-DATE-R REDEFINES COVL-EXPIRY-DATE.
               10  COVL-YYYY  PIC 9(4).
               10  COVL-MM    PIC 99.
               10  COVL-DD    PIC 99.
           05  COVL-PERIL-CODE            PIC X(4).
           05  COVL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVL-UPDATED-TS            PIC X(26).
           05  COVL-LINE-COUNT            PIC S9(9) COMP.
           05  COVL-CREATED-BY            PIC X(12).
           05  COVL-FILLER          PIC X(22).
