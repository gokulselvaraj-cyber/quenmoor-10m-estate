      * ==================================================================
      * COPYBOOK : PAYM04WS - LEVANT MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM04WS.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(10).
           05  PAYM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYM-CREATED-TS            PIC X(26).
           05  PAYM-CARGO-CLASS           PIC X(4).
           05  PAYM-CANCELLED-FLAG        PIC X.
           05  PAYM-CURRENCY-CODE         PIC X(3).
           05  PAYM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYM-APPROVED-FLAG         PIC X.
           05  PAYM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYM-STATUS-CODE           PIC X(3).
           05  PAYM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYM-FILLER          PIC X(20).
