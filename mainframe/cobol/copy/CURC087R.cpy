      * ==================================================================
      * COPYBOOK : CURC087R - GULF1CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC087R.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(10).
           05  CURC-APPROVED-FLAG         PIC X.
           05  CURC-INSURED-NAME          PIC X(60).
           05  CURC-UPDATED-TS            PIC X(26).
           05  CURC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURC-BROKER-REF            PIC X(14).
           05  CURC-TREATY-REF            PIC X(12).
           05  CURC-VOYAGE-REF            PIC X(16).
           05  CURC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURC-FILLER          PIC X(31).
