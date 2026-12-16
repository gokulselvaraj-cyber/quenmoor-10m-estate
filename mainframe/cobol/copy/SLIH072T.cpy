      * ==================================================================
      * COPYBOOK : SLIH072T - NORDIC1HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH072T.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(12).
           05  SLIH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIH-COUNTRY-CODE          PIC X(2).
           05  SLIH-EXPIRY-DATE           PIC 9(8).
           05  SLIH-EXPIRY-DATE-R REDEFINES SLIH-EXPIRY-DATE.
               10  SLIH-YYYY  PIC 9(4).
               10  SLIH-MM    PIC 99.
               10  SLIH-DD    PIC 99.
           05  SLIH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIH-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIH-CARGO-CLASS           PIC X(4).
           05  SLIH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIH-LIEN-FLAG             PIC X.
           05  SLIH-FILLER          PIC X(21).
