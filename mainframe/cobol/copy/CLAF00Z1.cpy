      * ==================================================================
      * COPYBOOK : CLAF00Z1 - EMEA FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF00Z1.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(16).
           05  CLAF-CARGO-CLASS           PIC X(4).
           05  CLAF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAF-BROKER-REF            PIC X(14).
           05  CLAF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAF-CREATED-TS            PIC X(26).
           05  CLAF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-CURRENCY-CODE         PIC X(3).
           05  CLAF-FILLER          PIC X(29).
