      * ==================================================================
      * COPYBOOK : QUOC05GQ - EMEA1CARGO QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOC05GQ.
           05  QUOC-REC-TYPE        PIC X(2).
           05  QUOC-QUOTE-NO              PIC X(12).
           05  QUOC-CARGO-REF             PIC X(12).
           05  QUOC-PRIORITY              PIC S9(9) COMP.
           05  QUOC-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOC-STATUS-CODE           PIC X(3).
           05  QUOC-CREATED-BY            PIC X(12).
           05  QUOC-SETTLEMENT-DATE       PIC 9(8).
           05  QUOC-SETTLEMENT-DATE-R REDEFINES QUOC-SETTLEMENT-DATE.
               10  QUOC-YYYY  PIC 9(4).
               10  QUOC-MM    PIC 99.
               10  QUOC-DD    PIC 99.
           05  QUOC-CANCELLED-FLAG        PIC X.
           05  QUOC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOC-TREATY-REF            PIC X(12).
           05  QUOC-FILLER          PIC X(18).
