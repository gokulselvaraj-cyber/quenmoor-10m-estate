      * ==================================================================
      * COPYBOOK : BINT00QG - EMEA TRANSIT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINT00QG.
           05  BINT-REC-TYPE        PIC X(2).
           05  BINT-BINDER-NO             PIC X(12).
           05  BINT-TRANSIT-REF           PIC X(16).
           05  BINT-CREATED-TS            PIC X(26).
           05  BINT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINT-INSURED-NAME          PIC X(60).
           05  BINT-CARGO-CLASS           PIC X(4).
           05  BINT-CREATED-BY            PIC X(12).
           05  BINT-VESSEL-NAME           PIC X(40).
           05  BINT-CANCELLED-FLAG        PIC X.
           05  BINT-PERIL-CODE            PIC X(4).
           05  BINT-CURRENCY-CODE         PIC X(3).
           05  BINT-UPDATED-TS            PIC X(26).
           05  BINT-FILLER          PIC X(32).
