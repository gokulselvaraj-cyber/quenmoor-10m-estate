      * ==================================================================
      * COPYBOOK : SETI03D3 - GULF INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI03D3.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(10).
           05  SETI-PORT-OF-DISCHARGE     PIC X(5).
           05  SETI-UPDATED-TS            PIC X(26).
           05  SETI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETI-QUANTITY              PIC S9(9) COMP.
           05  SETI-SURVEYOR-REF          PIC X(12).
           05  SETI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETI-FILLER          PIC X(31).
