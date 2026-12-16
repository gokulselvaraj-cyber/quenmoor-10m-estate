      * ==================================================================
      * COPYBOOK : COML078I - IBERIA1LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML078I.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(16).
           05  COML-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COML-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COML-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COML-QUANTITY              PIC S9(9) COMP.
           05  COML-CANCELLED-FLAG        PIC X.
           05  COML-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COML-SURVEYOR-REF          PIC X(12).
           05  COML-FILLER          PIC X(34).
