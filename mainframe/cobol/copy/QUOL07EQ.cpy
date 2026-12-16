      * ==================================================================
      * COPYBOOK : QUOL07EQ - IBERIA1LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL07EQ.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(10).
           05  QUOL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOL-VESSEL-NAME           PIC X(40).
           05  QUOL-INSURED-NAME          PIC X(60).
           05  QUOL-EXPIRY-DATE           PIC 9(8).
           05  QUOL-EXPIRY-DATE-R REDEFINES QUOL-EXPIRY-DATE.
               10  QUOL-YYYY  PIC 9(4).
               10  QUOL-MM    PIC 99.
               10  QUOL-DD    PIC 99.
           05  QUOL-CONTACT-EMAIL         PIC X(80).
           05  QUOL-CARGO-CLASS           PIC X(4).
           05  QUOL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOL-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOL-BROKER-REF            PIC X(14).
           05  QUOL-EFFECTIVE-DATE        PIC 9(8).
           05  QUOL-EFFECTIVE-DATE-R REDEFINES QUOL-EFFECTIVE-DATE.
               10  QUOL-YYYY  PIC 9(4).
               10  QUOL-MM    PIC 99.
               10  QUOL-DD    PIC 99.
           05  QUOL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOL-QUANTITY              PIC S9(9) COMP.
           05  QUOL-FILLER          PIC X(18).
