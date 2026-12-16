      * ==================================================================
      * COPYBOOK : ALLC054Y - EMEA1CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC054Y.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(16).
           05  ALLC-VESSEL-NAME           PIC X(40).
           05  ALLC-CARGO-CLASS           PIC X(4).
           05  ALLC-CURRENCY-CODE         PIC X(3).
           05  ALLC-EFFECTIVE-DATE        PIC 9(8).
           05  ALLC-EFFECTIVE-DATE-R REDEFINES ALLC-EFFECTIVE-DATE.
               10  ALLC-YYYY  PIC 9(4).
               10  ALLC-MM    PIC 99.
               10  ALLC-DD    PIC 99.
           05  ALLC-REMARKS               PIC X(120).
           05  ALLC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLC-COUNTRY-CODE          PIC X(2).
           05  ALLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLC-FILLER          PIC X(26).
