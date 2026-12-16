      * ==================================================================
      * COPYBOOK : SETR07HF - IBERIA1REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR07HF.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(12).
           05  SETR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETR-PRIORITY              PIC S9(9) COMP.
           05  SETR-SURVEYOR-REF          PIC X(12).
           05  SETR-INSURED-NAME          PIC X(60).
           05  SETR-COUNTRY-CODE          PIC X(2).
           05  SETR-EFFECTIVE-DATE        PIC 9(8).
           05  SETR-EFFECTIVE-DATE-R REDEFINES SETR-EFFECTIVE-DATE.
               10  SETR-YYYY  PIC 9(4).
               10  SETR-MM    PIC 99.
               10  SETR-DD    PIC 99.
           05  SETR-PERIL-CODE            PIC X(4).
           05  SETR-FILLER          PIC X(19).
