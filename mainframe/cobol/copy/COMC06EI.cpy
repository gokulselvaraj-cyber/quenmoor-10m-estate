      * ==================================================================
      * COPYBOOK : COMC06EI - AMER1CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC06EI.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(16).
           05  COMC-CANCELLED-FLAG        PIC X.
           05  COMC-UPDATED-TS            PIC X(26).
           05  COMC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMC-REMARKS               PIC X(120).
           05  COMC-INSURED-NAME          PIC X(60).
           05  COMC-CREATED-BY            PIC X(12).
           05  COMC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMC-FILLER          PIC X(34).
