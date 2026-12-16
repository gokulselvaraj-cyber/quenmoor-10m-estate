      * ==================================================================
      * COPYBOOK : CEST051J - EMEA1TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST051J.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(12).
           05  CEST-INSURED-NAME          PIC X(60).
           05  CEST-COUNTRY-CODE          PIC X(2).
           05  CEST-TREATY-REF            PIC X(12).
           05  CEST-CURRENCY-CODE         PIC X(3).
           05  CEST-CARGO-CLASS           PIC X(4).
           05  CEST-SURVEYOR-REF          PIC X(12).
           05  CEST-CREATED-TS            PIC X(26).
           05  CEST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CEST-FILLER          PIC X(23).
