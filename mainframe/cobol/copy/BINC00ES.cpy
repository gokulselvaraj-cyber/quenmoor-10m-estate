      * ==================================================================
      * COPYBOOK : BINC00ES - CARGO BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINC00ES.
           05  BINC-REC-TYPE        PIC X(2).
           05  BINC-BINDER-NO             PIC X(12).
           05  BINC-CARGO-REF             PIC X(10).
           05  BINC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINC-STATUS-CODE           PIC X(3).
           05  BINC-CONTACT-EMAIL         PIC X(80).
           05  BINC-REMARKS               PIC X(120).
           05  BINC-LINE-COUNT            PIC S9(9) COMP.
           05  BINC-EFFECTIVE-DATE        PIC 9(8).
           05  BINC-EFFECTIVE-DATE-R REDEFINES BINC-EFFECTIVE-DATE.
               10  BINC-YYYY  PIC 9(4).
               10  BINC-MM    PIC 99.
               10  BINC-DD    PIC 99.
           05  BINC-PORT-OF-DISCHARGE     PIC X(5).
           05  BINC-VOYAGE-REF            PIC X(16).
           05  BINC-FILLER          PIC X(20).
