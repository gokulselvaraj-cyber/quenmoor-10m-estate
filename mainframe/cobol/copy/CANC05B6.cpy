      * ==================================================================
      * COPYBOOK : CANC05B6 - EMEA1CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC05B6.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(16).
           05  CANC-LIEN-FLAG             PIC X.
           05  CANC-CANCELLED-FLAG        PIC X.
           05  CANC-CREATED-TS            PIC X(26).
           05  CANC-TREATY-REF            PIC X(12).
           05  CANC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANC-CURRENCY-CODE         PIC X(3).
           05  CANC-APPROVED-FLAG         PIC X.
           05  CANC-LINE-COUNT            PIC S9(9) COMP.
           05  CANC-FILLER          PIC X(34).
