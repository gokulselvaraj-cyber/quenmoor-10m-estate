      * ==================================================================
      * COPYBOOK : PORB03O2 - GULF BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB03O2.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(10).
           05  PORB-EFFECTIVE-DATE        PIC 9(8).
           05  PORB-EFFECTIVE-DATE-R REDEFINES PORB-EFFECTIVE-DATE.
               10  PORB-YYYY  PIC 9(4).
               10  PORB-MM    PIC 99.
               10  PORB-DD    PIC 99.
           05  PORB-CARGO-CLASS           PIC X(4).
           05  PORB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORB-CANCELLED-FLAG        PIC X.
           05  PORB-CURRENCY-CODE         PIC X(3).
           05  PORB-PERIL-CODE            PIC X(4).
           05  PORB-LINE-COUNT            PIC S9(9) COMP.
           05  PORB-FILLER          PIC X(18).
