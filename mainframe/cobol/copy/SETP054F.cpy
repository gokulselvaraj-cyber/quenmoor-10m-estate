      * ==================================================================
      * COPYBOOK : SETP054F - EMEA1PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP054F.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(10).
           05  SETP-PRIORITY              PIC S9(9) COMP.
           05  SETP-PORT-OF-DISCHARGE     PIC X(5).
           05  SETP-CREATED-TS            PIC X(26).
           05  SETP-STATUS-CODE           PIC X(3).
           05  SETP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETP-LIEN-FLAG             PIC X.
           05  SETP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETP-CARGO-CLASS           PIC X(4).
           05  SETP-CURRENCY-CODE         PIC X(3).
           05  SETP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETP-FILLER          PIC X(31).
