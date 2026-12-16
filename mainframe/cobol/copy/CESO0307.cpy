      * ==================================================================
      * COPYBOOK : CESO0307 - IBERIA OFFSHORE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESO0307.
           05  CESO-REC-TYPE        PIC X(2).
           05  CESO-CESSION-NO            PIC X(12).
           05  CESO-OFFSHORE-REF          PIC X(16).
           05  CESO-CANCELLED-FLAG        PIC X.
           05  CESO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESO-STATUS-CODE           PIC X(3).
           05  CESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESO-UPDATED-TS            PIC X(26).
           05  CESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESO-COUNTRY-CODE          PIC X(2).
           05  CESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESO-CARGO-CLASS           PIC X(4).
           05  CESO-PRIORITY              PIC S9(9) COMP.
           05  CESO-FILLER          PIC X(23).
