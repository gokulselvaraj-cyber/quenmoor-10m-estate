      * ==================================================================
      * COPYBOOK : ALLC07WY - GULF1CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC07WY.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(16).
           05  ALLC-VOYAGE-REF            PIC X(16).
           05  ALLC-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLC-LINE-COUNT            PIC S9(9) COMP.
           05  ALLC-APPROVED-FLAG         PIC X.
           05  ALLC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLC-FILLER          PIC X(26).
