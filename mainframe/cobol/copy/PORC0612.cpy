      * ==================================================================
      * COPYBOOK : PORC0612 - APAC1CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC0612.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(12).
           05  PORC-PERIL-CODE            PIC X(4).
           05  PORC-CURRENCY-CODE         PIC X(3).
           05  PORC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORC-VOYAGE-REF            PIC X(16).
           05  PORC-FILLER          PIC X(30).
