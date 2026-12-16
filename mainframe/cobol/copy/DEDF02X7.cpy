      * ==================================================================
      * COPYBOOK : DEDF02X7 - IBERIA FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF02X7.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(10).
           05  DEDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDF-BROKER-REF            PIC X(14).
           05  DEDF-APPROVED-FLAG         PIC X.
           05  DEDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDF-CARGO-CLASS           PIC X(4).
           05  DEDF-LINE-COUNT            PIC S9(9) COMP.
           05  DEDF-FILLER          PIC X(35).
