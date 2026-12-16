      * ==================================================================
      * COPYBOOK : CANF03JU - GULF FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF03JU.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(16).
           05  CANF-CANCELLED-FLAG        PIC X.
           05  CANF-PORT-OF-LOADING       PIC X(5).
           05  CANF-CONTACT-EMAIL         PIC X(80).
           05  CANF-APPROVED-FLAG         PIC X.
           05  CANF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANF-COUNTRY-CODE          PIC X(2).
           05  CANF-EXPIRY-DATE           PIC 9(8).
           05  CANF-EXPIRY-DATE-R REDEFINES CANF-EXPIRY-DATE.
               10  CANF-YYYY  PIC 9(4).
               10  CANF-MM    PIC 99.
               10  CANF-DD    PIC 99.
           05  CANF-CARGO-CLASS           PIC X(4).
           05  CANF-LINE-COUNT            PIC S9(9) COMP.
           05  CANF-FILLER          PIC X(34).
