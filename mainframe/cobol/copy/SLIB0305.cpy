      * ==================================================================
      * COPYBOOK : SLIB0305 - IBERIA BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB0305.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(12).
           05  SLIB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIB-PERIL-CODE            PIC X(4).
           05  SLIB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIB-LIEN-FLAG             PIC X.
           05  SLIB-CURRENCY-CODE         PIC X(3).
           05  SLIB-LINE-COUNT            PIC S9(9) COMP.
           05  SLIB-PRIORITY              PIC S9(9) COMP.
           05  SLIB-CARGO-CLASS           PIC X(4).
           05  SLIB-PORT-OF-LOADING       PIC X(5).
           05  SLIB-EFFECTIVE-DATE        PIC 9(8).
           05  SLIB-EFFECTIVE-DATE-R REDEFINES SLIB-EFFECTIVE-DATE.
               10  SLIB-YYYY  PIC 9(4).
               10  SLIB-MM    PIC 99.
               10  SLIB-DD    PIC 99.
           05  SLIB-FILLER          PIC X(21).
