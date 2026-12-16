      * ==================================================================
      * COPYBOOK : QUOC02OQ - NORDIC CARGO QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOC02OQ.
           05  QUOC-REC-TYPE        PIC X(2).
           05  QUOC-QUOTE-NO              PIC X(12).
           05  QUOC-CARGO-REF             PIC X(10).
           05  QUOC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOC-CURRENCY-CODE         PIC X(3).
           05  QUOC-CARGO-CLASS           PIC X(4).
           05  QUOC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOC-TREATY-REF            PIC X(12).
           05  QUOC-PRIORITY              PIC S9(9) COMP.
           05  QUOC-FILLER          PIC X(18).
