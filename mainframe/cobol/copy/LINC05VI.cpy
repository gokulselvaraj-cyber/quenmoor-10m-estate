      * ==================================================================
      * COPYBOOK : LINC05VI - APAC1CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC05VI.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(16).
           05  LINC-PRIORITY              PIC S9(9) COMP.
           05  LINC-VOYAGE-REF            PIC X(16).
           05  LINC-QUANTITY              PIC S9(9) COMP.
           05  LINC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINC-CREATED-TS            PIC X(26).
           05  LINC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINC-FILLER          PIC X(22).
