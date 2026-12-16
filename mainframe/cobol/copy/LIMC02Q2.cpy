      * ==================================================================
      * COPYBOOK : LIMC02Q2 - NORDIC CARGO LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMC02Q2.
           05  LIMC-REC-TYPE        PIC X(2).
           05  LIMC-LIMIT-NO              PIC X(12).
           05  LIMC-CARGO-REF             PIC X(12).
           05  LIMC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMC-STATUS-CODE           PIC X(3).
           05  LIMC-UPDATED-TS            PIC X(26).
           05  LIMC-APPROVED-FLAG         PIC X.
           05  LIMC-EFFECTIVE-DATE        PIC 9(8).
           05  LIMC-EFFECTIVE-DATE-R REDEFINES LIMC-EFFECTIVE-DATE.
               10  LIMC-YYYY  PIC 9(4).
               10  LIMC-MM    PIC 99.
               10  LIMC-DD    PIC 99.
           05  LIMC-SETTLEMENT-DATE       PIC 9(8).
           05  LIMC-SETTLEMENT-DATE-R REDEFINES LIMC-SETTLEMENT-DATE.
               10  LIMC-YYYY  PIC 9(4).
               10  LIMC-MM    PIC 99.
               10  LIMC-DD    PIC 99.
           05  LIMC-QUANTITY              PIC S9(9) COMP.
           05  LIMC-CURRENCY-CODE         PIC X(3).
           05  LIMC-FILLER          PIC X(18).
