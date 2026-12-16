      * ==================================================================
      * COPYBOOK : TARC00WH - EMEA CARGO TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARC00WH.
           05  TARC-REC-TYPE        PIC X(2).
           05  TARC-TARIFF-NO             PIC X(12).
           05  TARC-CARGO-REF             PIC X(16).
           05  TARC-CARGO-CLASS           PIC X(4).
           05  TARC-COUNTRY-CODE          PIC X(2).
           05  TARC-STATUS-CODE           PIC X(3).
           05  TARC-LIEN-FLAG             PIC X.
           05  TARC-APPROVED-FLAG         PIC X.
           05  TARC-PORT-OF-LOADING       PIC X(5).
           05  TARC-LINE-COUNT            PIC S9(9) COMP.
           05  TARC-TREATY-REF            PIC X(12).
           05  TARC-CONTACT-EMAIL         PIC X(80).
           05  TARC-EXPIRY-DATE           PIC 9(8).
           05  TARC-EXPIRY-DATE-R REDEFINES TARC-EXPIRY-DATE.
               10  TARC-YYYY  PIC 9(4).
               10  TARC-MM    PIC 99.
               10  TARC-DD    PIC 99.
           05  TARC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARC-FILLER          PIC X(33).
