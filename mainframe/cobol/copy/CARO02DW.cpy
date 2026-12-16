      * ==================================================================
      * COPYBOOK : CARO02DW - NORDIC OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO02DW.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(10).
           05  CARO-SETTLEMENT-DATE       PIC 9(8).
           05  CARO-SETTLEMENT-DATE-R REDEFINES CARO-SETTLEMENT-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-SURVEYOR-REF          PIC X(12).
           05  CARO-CONTACT-EMAIL         PIC X(80).
           05  CARO-CARGO-CLASS           PIC X(4).
           05  CARO-PERIL-CODE            PIC X(4).
           05  CARO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARO-QUANTITY              PIC S9(9) COMP.
           05  CARO-CANCELLED-FLAG        PIC X.
           05  CARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARO-UPDATED-TS            PIC X(26).
           05  CARO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARO-FILLER          PIC X(36).
