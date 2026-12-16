      * ==================================================================
      * COPYBOOK : COML02SI - IBERIA LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML02SI.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(12).
           05  COML-LINE-COUNT            PIC S9(9) COMP.
           05  COML-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COML-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COML-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COML-UPDATED-TS            PIC X(26).
           05  COML-REMARKS               PIC X(120).
           05  COML-CREATED-TS            PIC X(26).
           05  COML-INSURED-NAME          PIC X(60).
           05  COML-QUANTITY              PIC S9(9) COMP.
           05  COML-BROKER-REF            PIC X(14).
           05  COML-CREATED-BY            PIC X(12).
           05  COML-TREATY-REF            PIC X(12).
           05  COML-FILLER          PIC X(34).
