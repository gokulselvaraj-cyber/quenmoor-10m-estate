      * ==================================================================
      * COPYBOOK : COML03CI - GULF LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML03CI.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(16).
           05  COML-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COML-VESSEL-NAME           PIC X(40).
           05  COML-INSURED-NAME          PIC X(60).
           05  COML-COUNTRY-CODE          PIC X(2).
           05  COML-CREATED-TS            PIC X(26).
           05  COML-SETTLEMENT-DATE       PIC 9(8).
           05  COML-SETTLEMENT-DATE-R REDEFINES COML-SETTLEMENT-DATE.
               10  COML-YYYY  PIC 9(4).
               10  COML-MM    PIC 99.
               10  COML-DD    PIC 99.
           05  COML-CARGO-CLASS           PIC X(4).
           05  COML-FILLER          PIC X(34).
