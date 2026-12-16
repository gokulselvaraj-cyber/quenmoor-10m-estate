      * ==================================================================
      * COPYBOOK : DEDC06WJ - NORDIC1CARGO DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDC06WJ.
           05  DEDC-REC-TYPE        PIC X(2).
           05  DEDC-DEDUCTIBLE-NO         PIC X(12).
           05  DEDC-CARGO-REF             PIC X(12).
           05  DEDC-CARGO-CLASS           PIC X(4).
           05  DEDC-REMARKS               PIC X(120).
           05  DEDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDC-PERIL-CODE            PIC X(4).
           05  DEDC-SURVEYOR-REF          PIC X(12).
           05  DEDC-VOYAGE-REF            PIC X(16).
           05  DEDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDC-CREATED-TS            PIC X(26).
           05  DEDC-CANCELLED-FLAG        PIC X.
           05  DEDC-CURRENCY-CODE         PIC X(3).
           05  DEDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDC-FILLER          PIC X(35).
