      * ==================================================================
      * COPYBOOK : CANC0836 - GULF1CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC0836.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(10).
           05  CANC-APPROVED-FLAG         PIC X.
           05  CANC-EFFECTIVE-DATE        PIC 9(8).
           05  CANC-EFFECTIVE-DATE-R REDEFINES CANC-EFFECTIVE-DATE.
               10  CANC-YYYY  PIC 9(4).
               10  CANC-MM    PIC 99.
               10  CANC-DD    PIC 99.
           05  CANC-STATUS-CODE           PIC X(3).
           05  CANC-LINE-COUNT            PIC S9(9) COMP.
           05  CANC-CONTACT-EMAIL         PIC X(80).
           05  CANC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANC-EXPIRY-DATE           PIC 9(8).
           05  CANC-EXPIRY-DATE-R REDEFINES CANC-EXPIRY-DATE.
               10  CANC-YYYY  PIC 9(4).
               10  CANC-MM    PIC 99.
               10  CANC-DD    PIC 99.
           05  CANC-CARGO-CLASS           PIC X(4).
           05  CANC-FILLER          PIC X(34).
