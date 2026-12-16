      * ==================================================================
      * COPYBOOK : CANC01F6 - APAC CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC01F6.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(16).
           05  CANC-LINE-COUNT            PIC S9(9) COMP.
           05  CANC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANC-PRIORITY              PIC S9(9) COMP.
           05  CANC-CANCELLED-FLAG        PIC X.
           05  CANC-CURRENCY-CODE         PIC X(3).
           05  CANC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANC-STATUS-CODE           PIC X(3).
           05  CANC-FILLER          PIC X(34).
