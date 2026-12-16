      * ==================================================================
      * COPYBOOK : INVC05Z3 - APAC1CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC05Z3.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(16).
           05  INVC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVC-EXPIRY-DATE           PIC 9(8).
           05  INVC-EXPIRY-DATE-R REDEFINES INVC-EXPIRY-DATE.
               10  INVC-YYYY  PIC 9(4).
               10  INVC-MM    PIC 99.
               10  INVC-DD    PIC 99.
           05  INVC-LIEN-FLAG             PIC X.
           05  INVC-CREATED-TS            PIC X(26).
           05  INVC-TREATY-REF            PIC X(12).
           05  INVC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVC-FILLER          PIC X(31).
