      * ==================================================================
      * COPYBOOK : COML07SI - GULF1LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML07SI.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(12).
           05  COML-PRIORITY              PIC S9(9) COMP.
           05  COML-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COML-VESSEL-NAME           PIC X(40).
           05  COML-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COML-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COML-STATUS-CODE           PIC X(3).
           05  COML-LINE-COUNT            PIC S9(9) COMP.
           05  COML-CARGO-CLASS           PIC X(4).
           05  COML-FILLER          PIC X(34).
