      * ==================================================================
      * COPYBOOK : BORC0059 - CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC0059.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(10).
           05  BORC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORC-STATUS-CODE           PIC X(3).
           05  BORC-CREATED-BY            PIC X(12).
           05  BORC-CANCELLED-FLAG        PIC X.
           05  BORC-UPDATED-TS            PIC X(26).
           05  BORC-PORT-OF-DISCHARGE     PIC X(5).
           05  BORC-INSURED-NAME          PIC X(60).
           05  BORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORC-FILLER          PIC X(37).
