      * ==================================================================
      * COPYBOOK : WARB04XZ - LEVANT BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB04XZ.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(12).
           05  WARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARB-PRIORITY              PIC S9(9) COMP.
           05  WARB-UPDATED-TS            PIC X(26).
           05  WARB-CURRENCY-CODE         PIC X(3).
           05  WARB-CARGO-CLASS           PIC X(4).
           05  WARB-STATUS-CODE           PIC X(3).
           05  WARB-SURVEYOR-REF          PIC X(12).
           05  WARB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARB-QUANTITY              PIC S9(9) COMP.
           05  WARB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARB-FILLER          PIC X(39).
