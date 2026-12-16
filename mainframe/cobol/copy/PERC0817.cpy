      * ==================================================================
      * COPYBOOK : PERC0817 - GULF1CARGO PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERC0817.
           05  PERC-REC-TYPE        PIC X(2).
           05  PERC-PERIL-NO              PIC X(12).
           05  PERC-CARGO-REF             PIC X(16).
           05  PERC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERC-PRIORITY              PIC S9(9) COMP.
           05  PERC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERC-BROKER-REF            PIC X(14).
           05  PERC-CREATED-TS            PIC X(26).
           05  PERC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERC-FILLER          PIC X(35).
