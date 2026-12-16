      * ==================================================================
      * COPYBOOK : SETC04C3 - BALTIC CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC04C3.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(10).
           05  SETC-SURVEYOR-REF          PIC X(12).
           05  SETC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETC-UPDATED-TS            PIC X(26).
           05  SETC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETC-VOYAGE-REF            PIC X(16).
           05  SETC-BROKER-REF            PIC X(14).
           05  SETC-FILLER          PIC X(19).
