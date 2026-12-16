      * ==================================================================
      * COPYBOOK : SETL03I3 - GULF LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL03I3.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(10).
           05  SETL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETL-COUNTRY-CODE          PIC X(2).
           05  SETL-VOYAGE-REF            PIC X(16).
           05  SETL-CREATED-TS            PIC X(26).
           05  SETL-LINE-COUNT            PIC S9(9) COMP.
           05  SETL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETL-INSURED-NAME          PIC X(60).
           05  SETL-CARGO-CLASS           PIC X(4).
           05  SETL-FILLER          PIC X(19).
