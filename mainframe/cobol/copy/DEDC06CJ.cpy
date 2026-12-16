      * ==================================================================
      * COPYBOOK : DEDC06CJ - AMER1CARGO DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDC06CJ.
           05  DEDC-REC-TYPE        PIC X(2).
           05  DEDC-DEDUCTIBLE-NO         PIC X(12).
           05  DEDC-CARGO-REF             PIC X(12).
           05  DEDC-CONTACT-EMAIL         PIC X(80).
           05  DEDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDC-PERIL-CODE            PIC X(4).
           05  DEDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDC-EXPIRY-DATE           PIC 9(8).
           05  DEDC-EXPIRY-DATE-R REDEFINES DEDC-EXPIRY-DATE.
               10  DEDC-YYYY  PIC 9(4).
               10  DEDC-MM    PIC 99.
               10  DEDC-DD    PIC 99.
           05  DEDC-STATUS-CODE           PIC X(3).
           05  DEDC-UPDATED-TS            PIC X(26).
           05  DEDC-SETTLEMENT-DATE       PIC 9(8).
           05  DEDC-SETTLEMENT-DATE-R REDEFINES DEDC-SETTLEMENT-DATE.
               10  DEDC-YYYY  PIC 9(4).
               10  DEDC-MM    PIC 99.
               10  DEDC-DD    PIC 99.
           05  DEDC-CREATED-TS            PIC X(26).
           05  DEDC-BROKER-REF            PIC X(14).
           05  DEDC-FILLER          PIC X(35).
