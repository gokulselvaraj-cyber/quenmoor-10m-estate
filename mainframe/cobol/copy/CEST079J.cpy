      * ==================================================================
      * COPYBOOK : CEST079J - IBERIA1TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST079J.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(16).
           05  CEST-APPROVED-FLAG         PIC X.
           05  CEST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CEST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CEST-QUANTITY              PIC S9(9) COMP.
           05  CEST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CEST-PRIORITY              PIC S9(9) COMP.
           05  CEST-PERIL-CODE            PIC X(4).
           05  CEST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CEST-CARGO-CLASS           PIC X(4).
           05  CEST-FILLER          PIC X(23).
