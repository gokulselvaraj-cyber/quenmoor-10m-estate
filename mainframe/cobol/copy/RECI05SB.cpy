      * ==================================================================
      * COPYBOOK : RECI05SB - APAC1INLAND RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI05SB.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECONCILIATION-NO     PIC X(12).
           05  RECI-INLAND-REF            PIC X(12).
           05  RECI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECI-STATUS-CODE           PIC X(3).
           05  RECI-CANCELLED-FLAG        PIC X.
           05  RECI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECI-CARGO-CLASS           PIC X(4).
           05  RECI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECI-QUANTITY              PIC S9(9) COMP.
           05  RECI-PORT-OF-DISCHARGE     PIC X(5).
           05  RECI-CURRENCY-CODE         PIC X(3).
           05  RECI-CONTACT-EMAIL         PIC X(80).
           05  RECI-FILLER          PIC X(27).
