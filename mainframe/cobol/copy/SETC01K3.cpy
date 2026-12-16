      * ==================================================================
      * COPYBOOK : SETC01K3 - APAC CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC01K3.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(16).
           05  SETC-UPDATED-TS            PIC X(26).
           05  SETC-CURRENCY-CODE         PIC X(3).
           05  SETC-LINE-COUNT            PIC S9(9) COMP.
           05  SETC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETC-TREATY-REF            PIC X(12).
           05  SETC-APPROVED-FLAG         PIC X.
           05  SETC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETC-PORT-OF-DISCHARGE     PIC X(5).
           05  SETC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETC-FILLER          PIC X(19).
