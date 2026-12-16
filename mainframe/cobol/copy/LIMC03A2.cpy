      * ==================================================================
      * COPYBOOK : LIMC03A2 - IBERIA CARGO LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMC03A2.
           05  LIMC-REC-TYPE        PIC X(2).
           05  LIMC-LIMIT-NO              PIC X(12).
           05  LIMC-CARGO-REF             PIC X(12).
           05  LIMC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMC-SURVEYOR-REF          PIC X(12).
           05  LIMC-LIEN-FLAG             PIC X.
           05  LIMC-CANCELLED-FLAG        PIC X.
           05  LIMC-REMARKS               PIC X(120).
           05  LIMC-EFFECTIVE-DATE        PIC 9(8).
           05  LIMC-EFFECTIVE-DATE-R REDEFINES LIMC-EFFECTIVE-DATE.
               10  LIMC-YYYY  PIC 9(4).
               10  LIMC-MM    PIC 99.
               10  LIMC-DD    PIC 99.
           05  LIMC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMC-LINE-COUNT            PIC S9(9) COMP.
           05  LIMC-PORT-OF-LOADING       PIC X(5).
           05  LIMC-FILLER          PIC X(18).
