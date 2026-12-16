      * ==================================================================
      * COPYBOOK : COMC01EI - APAC CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC01EI.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(12).
           05  COMC-PORT-OF-DISCHARGE     PIC X(5).
           05  COMC-INSURED-NAME          PIC X(60).
           05  COMC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMC-PRIORITY              PIC S9(9) COMP.
           05  COMC-CARGO-CLASS           PIC X(4).
           05  COMC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMC-UPDATED-TS            PIC X(26).
           05  COMC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMC-QUANTITY              PIC S9(9) COMP.
           05  COMC-LIEN-FLAG             PIC X.
           05  COMC-APPROVED-FLAG         PIC X.
           05  COMC-FILLER          PIC X(34).
