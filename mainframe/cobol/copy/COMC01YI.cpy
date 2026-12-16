      * ==================================================================
      * COPYBOOK : COMC01YI - AMER CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC01YI.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(10).
           05  COMC-QUANTITY              PIC S9(9) COMP.
           05  COMC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMC-TREATY-REF            PIC X(12).
           05  COMC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMC-CANCELLED-FLAG        PIC X.
           05  COMC-APPROVED-FLAG         PIC X.
           05  COMC-REMARKS               PIC X(120).
           05  COMC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMC-FILLER          PIC X(34).
