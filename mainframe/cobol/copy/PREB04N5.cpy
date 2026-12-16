      * ==================================================================
      * COPYBOOK : PREB04N5 - LEVANT BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB04N5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(12).
           05  PREB-SETTLEMENT-DATE       PIC 9(8).
           05  PREB-SETTLEMENT-DATE-R REDEFINES PREB-SETTLEMENT-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREB-CREATED-BY            PIC X(12).
           05  PREB-UPDATED-TS            PIC X(26).
           05  PREB-CURRENCY-CODE         PIC X(3).
           05  PREB-EFFECTIVE-DATE        PIC 9(8).
           05  PREB-EFFECTIVE-DATE-R REDEFINES PREB-EFFECTIVE-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-QUANTITY              PIC S9(9) COMP.
           05  PREB-INSURED-NAME          PIC X(60).
           05  PREB-CREATED-TS            PIC X(26).
           05  PREB-FILLER          PIC X(33).
