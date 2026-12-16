      * ==================================================================
      * COPYBOOK : CANC0476 - BALTIC CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC0476.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(12).
           05  CANC-BROKER-REF            PIC X(14).
           05  CANC-LIEN-FLAG             PIC X.
           05  CANC-INSURED-NAME          PIC X(60).
           05  CANC-CURRENCY-CODE         PIC X(3).
           05  CANC-APPROVED-FLAG         PIC X.
           05  CANC-CARGO-CLASS           PIC X(4).
           05  CANC-EFFECTIVE-DATE        PIC 9(8).
           05  CANC-EFFECTIVE-DATE-R REDEFINES CANC-EFFECTIVE-DATE.
               10  CANC-YYYY  PIC 9(4).
               10  CANC-MM    PIC 99.
               10  CANC-DD    PIC 99.
           05  CANC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANC-QUANTITY              PIC S9(9) COMP.
           05  CANC-VESSEL-NAME           PIC X(40).
           05  CANC-PORT-OF-LOADING       PIC X(5).
           05  CANC-FILLER          PIC X(34).
