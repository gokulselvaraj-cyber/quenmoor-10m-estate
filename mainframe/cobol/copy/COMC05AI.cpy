      * ==================================================================
      * COPYBOOK : COMC05AI - EMEA1CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC05AI.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(16).
           05  COMC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMC-QUANTITY              PIC S9(9) COMP.
           05  COMC-CARGO-CLASS           PIC X(4).
           05  COMC-VOYAGE-REF            PIC X(16).
           05  COMC-BROKER-REF            PIC X(14).
           05  COMC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMC-APPROVED-FLAG         PIC X.
           05  COMC-STATUS-CODE           PIC X(3).
           05  COMC-FILLER          PIC X(34).
