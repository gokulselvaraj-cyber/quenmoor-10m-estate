      * ==================================================================
      * COPYBOOK : INVC03R3 - GULF CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC03R3.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(12).
           05  INVC-STATUS-CODE           PIC X(3).
           05  INVC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVC-BROKER-REF            PIC X(14).
           05  INVC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVC-CANCELLED-FLAG        PIC X.
           05  INVC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVC-APPROVED-FLAG         PIC X.
           05  INVC-EXPIRY-DATE           PIC 9(8).
           05  INVC-EXPIRY-DATE-R REDEFINES INVC-EXPIRY-DATE.
               10  INVC-YYYY  PIC 9(4).
               10  INVC-MM    PIC 99.
               10  INVC-DD    PIC 99.
           05  INVC-FILLER          PIC X(31).
