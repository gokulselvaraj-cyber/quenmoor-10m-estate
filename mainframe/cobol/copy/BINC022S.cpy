      * ==================================================================
      * COPYBOOK : BINC022S - AMER CARGO BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINC022S.
           05  BINC-REC-TYPE        PIC X(2).
           05  BINC-BINDER-NO             PIC X(12).
           05  BINC-CARGO-REF             PIC X(16).
           05  BINC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINC-STATUS-CODE           PIC X(3).
           05  BINC-CANCELLED-FLAG        PIC X.
           05  BINC-BROKER-REF            PIC X(14).
           05  BINC-TREATY-REF            PIC X(12).
           05  BINC-PERIL-CODE            PIC X(4).
           05  BINC-CURRENCY-CODE         PIC X(3).
           05  BINC-FILLER          PIC X(20).
