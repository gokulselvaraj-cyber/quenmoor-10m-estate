      * ==================================================================
      * COPYBOOK : CANC02J6 - NORDIC CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC02J6.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(10).
           05  CANC-CREATED-BY            PIC X(12).
           05  CANC-PORT-OF-LOADING       PIC X(5).
           05  CANC-LINE-COUNT            PIC S9(9) COMP.
           05  CANC-EXPIRY-DATE           PIC 9(8).
           05  CANC-EXPIRY-DATE-R REDEFINES CANC-EXPIRY-DATE.
               10  CANC-YYYY  PIC 9(4).
               10  CANC-MM    PIC 99.
               10  CANC-DD    PIC 99.
           05  CANC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANC-BROKER-REF            PIC X(14).
           05  CANC-REMARKS               PIC X(120).
           05  CANC-APPROVED-FLAG         PIC X.
           05  CANC-LIEN-FLAG             PIC X.
           05  CANC-FILLER          PIC X(34).
