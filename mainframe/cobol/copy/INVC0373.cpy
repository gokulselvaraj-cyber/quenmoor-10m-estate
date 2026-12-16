      * ==================================================================
      * COPYBOOK : INVC0373 - IBERIA CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC0373.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(16).
           05  INVC-CONTACT-EMAIL         PIC X(80).
           05  INVC-EFFECTIVE-DATE        PIC 9(8).
           05  INVC-EFFECTIVE-DATE-R REDEFINES INVC-EFFECTIVE-DATE.
               10  INVC-YYYY  PIC 9(4).
               10  INVC-MM    PIC 99.
               10  INVC-DD    PIC 99.
           05  INVC-APPROVED-FLAG         PIC X.
           05  INVC-PERIL-CODE            PIC X(4).
           05  INVC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVC-BROKER-REF            PIC X(14).
           05  INVC-CANCELLED-FLAG        PIC X.
           05  INVC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVC-CREATED-BY            PIC X(12).
           05  INVC-PORT-OF-DISCHARGE     PIC X(5).
           05  INVC-QUANTITY              PIC S9(9) COMP.
           05  INVC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVC-FILLER          PIC X(31).
