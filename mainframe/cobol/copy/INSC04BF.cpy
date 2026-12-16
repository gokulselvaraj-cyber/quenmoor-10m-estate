      * ==================================================================
      * COPYBOOK : INSC04BF - BALTIC CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC04BF.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-CURRENCY-CODE         PIC X(3).
           05  INSC-PERIL-CODE            PIC X(4).
           05  INSC-SETTLEMENT-DATE       PIC 9(8).
           05  INSC-SETTLEMENT-DATE-R REDEFINES INSC-SETTLEMENT-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-STATUS-CODE           PIC X(3).
           05  INSC-CREATED-BY            PIC X(12).
           05  INSC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSC-APPROVED-FLAG         PIC X.
           05  INSC-UPDATED-TS            PIC X(26).
           05  INSC-REMARKS               PIC X(120).
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-FILLER          PIC X(19).
