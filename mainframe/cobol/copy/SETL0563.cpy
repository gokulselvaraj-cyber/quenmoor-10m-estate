      * ==================================================================
      * COPYBOOK : SETL0563 - EMEA1LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL0563.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(10).
           05  SETL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETL-PRIORITY              PIC S9(9) COMP.
           05  SETL-PORT-OF-DISCHARGE     PIC X(5).
           05  SETL-CURRENCY-CODE         PIC X(3).
           05  SETL-CARGO-CLASS           PIC X(4).
           05  SETL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETL-PORT-OF-LOADING       PIC X(5).
           05  SETL-INSURED-NAME          PIC X(60).
           05  SETL-CREATED-TS            PIC X(26).
           05  SETL-FILLER          PIC X(19).
