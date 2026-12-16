      * ==================================================================
      * COPYBOOK : LEDL00T1 - EMEA LIABILITY LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDL00T1.
           05  LEDL-REC-TYPE        PIC X(2).
           05  LEDL-LEDGER-NO             PIC X(12).
           05  LEDL-LIABILITY-REF         PIC X(12).
           05  LEDL-CANCELLED-FLAG        PIC X.
           05  LEDL-UPDATED-TS            PIC X(26).
           05  LEDL-EFFECTIVE-DATE        PIC 9(8).
           05  LEDL-EFFECTIVE-DATE-R REDEFINES LEDL-EFFECTIVE-DATE.
               10  LEDL-YYYY  PIC 9(4).
               10  LEDL-MM    PIC 99.
               10  LEDL-DD    PIC 99.
           05  LEDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDL-SETTLEMENT-DATE       PIC 9(8).
           05  LEDL-SETTLEMENT-DATE-R REDEFINES LEDL-SETTLEMENT-DATE.
               10  LEDL-YYYY  PIC 9(4).
               10  LEDL-MM    PIC 99.
               10  LEDL-DD    PIC 99.
           05  LEDL-CURRENCY-CODE         PIC X(3).
           05  LEDL-STATUS-CODE           PIC X(3).
           05  LEDL-COUNTRY-CODE          PIC X(2).
           05  LEDL-PERIL-CODE            PIC X(4).
           05  LEDL-CREATED-BY            PIC X(12).
           05  LEDL-APPROVED-FLAG         PIC X.
           05  LEDL-LINE-COUNT            PIC S9(9) COMP.
           05  LEDL-FILLER          PIC X(29).
