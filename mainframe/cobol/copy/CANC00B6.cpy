      * ==================================================================
      * COPYBOOK : CANC00B6 - CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC00B6.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(12).
           05  CANC-SURVEYOR-REF          PIC X(12).
           05  CANC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANC-COUNTRY-CODE          PIC X(2).
           05  CANC-PRIORITY              PIC S9(9) COMP.
           05  CANC-EXPIRY-DATE           PIC 9(8).
           05  CANC-EXPIRY-DATE-R REDEFINES CANC-EXPIRY-DATE.
               10  CANC-YYYY  PIC 9(4).
               10  CANC-MM    PIC 99.
               10  CANC-DD    PIC 99.
           05  CANC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANC-QUANTITY              PIC S9(9) COMP.
           05  CANC-APPROVED-FLAG         PIC X.
           05  CANC-FILLER          PIC X(34).
