      * ==================================================================
      * COPYBOOK : CURI06OR - NORDIC1INLAND CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURI06OR.
           05  CURI-REC-TYPE        PIC X(2).
           05  CURI-CURRENCY-NO           PIC X(12).
           05  CURI-INLAND-REF            PIC X(12).
           05  CURI-REMARKS               PIC X(120).
           05  CURI-CREATED-BY            PIC X(12).
           05  CURI-CANCELLED-FLAG        PIC X.
           05  CURI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURI-CREATED-TS            PIC X(26).
           05  CURI-UPDATED-TS            PIC X(26).
           05  CURI-CARGO-CLASS           PIC X(4).
           05  CURI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURI-FILLER          PIC X(19).
