      * ==================================================================
      * COPYBOOK : INSC036G - IBERIA CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC036G.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-UPDATED-TS            PIC X(26).
           05  INSC-LINE-COUNT            PIC S9(9) COMP.
           05  INSC-SURVEYOR-REF          PIC X(12).
           05  INSC-EXPIRY-DATE           PIC 9(8).
           05  INSC-EXPIRY-DATE-R REDEFINES INSC-EXPIRY-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-LIEN-FLAG             PIC X.
           05  INSC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSC-CONTACT-EMAIL         PIC X(80).
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-FILLER          PIC X(32).
