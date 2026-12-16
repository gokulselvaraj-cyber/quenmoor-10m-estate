      * ==================================================================
      * COPYBOOK : ROUM07WC - GULF1MARINE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUM07WC.
           05  ROUM-REC-TYPE        PIC X(2).
           05  ROUM-ROUTE-NO              PIC X(12).
           05  ROUM-MARINE-REF            PIC X(16).
           05  ROUM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUM-REMARKS               PIC X(120).
           05  ROUM-LINE-COUNT            PIC S9(9) COMP.
           05  ROUM-VOYAGE-REF            PIC X(16).
           05  ROUM-CARGO-CLASS           PIC X(4).
           05  ROUM-CANCELLED-FLAG        PIC X.
           05  ROUM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUM-CURRENCY-CODE         PIC X(3).
           05  ROUM-STATUS-CODE           PIC X(3).
           05  ROUM-FILLER          PIC X(28).
