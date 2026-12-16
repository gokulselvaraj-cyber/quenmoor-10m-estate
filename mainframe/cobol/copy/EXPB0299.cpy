      * ==================================================================
      * COPYBOOK : EXPB0299 - NORDIC BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB0299.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(10).
           05  EXPB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPB-CREATED-TS            PIC X(26).
           05  EXPB-INSURED-NAME          PIC X(60).
           05  EXPB-CARGO-CLASS           PIC X(4).
           05  EXPB-QUANTITY              PIC S9(9) COMP.
           05  EXPB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPB-FILLER          PIC X(37).
