      * ==================================================================
      * COPYBOOK : PORC0892 - GULF1CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC0892.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(10).
           05  PORC-PORT-OF-DISCHARGE     PIC X(5).
           05  PORC-CARGO-CLASS           PIC X(4).
           05  PORC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORC-STATUS-CODE           PIC X(3).
           05  PORC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORC-CANCELLED-FLAG        PIC X.
           05  PORC-FILLER          PIC X(30).
