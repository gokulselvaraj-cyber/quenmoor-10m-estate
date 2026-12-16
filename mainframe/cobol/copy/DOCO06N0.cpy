      * ==================================================================
      * COPYBOOK : DOCO06N0 - AMER1OFFSHORE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCO06N0.
           05  DOCO-REC-TYPE        PIC X(2).
           05  DOCO-DOCUMENT-NO           PIC X(12).
           05  DOCO-OFFSHORE-REF          PIC X(16).
           05  DOCO-STATUS-CODE           PIC X(3).
           05  DOCO-CANCELLED-FLAG        PIC X.
           05  DOCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCO-CURRENCY-CODE         PIC X(3).
           05  DOCO-CREATED-BY            PIC X(12).
           05  DOCO-PORT-OF-LOADING       PIC X(5).
           05  DOCO-APPROVED-FLAG         PIC X.
           05  DOCO-FILLER          PIC X(28).
