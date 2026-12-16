      * ==================================================================
      * COPYBOOK : INVC00Z3 - EMEA CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC00Z3.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(10).
           05  INVC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVC-EXPIRY-DATE           PIC 9(8).
           05  INVC-EXPIRY-DATE-R REDEFINES INVC-EXPIRY-DATE.
               10  INVC-YYYY  PIC 9(4).
               10  INVC-MM    PIC 99.
               10  INVC-DD    PIC 99.
           05  INVC-CREATED-TS            PIC X(26).
           05  INVC-LINE-COUNT            PIC S9(9) COMP.
           05  INVC-EFFECTIVE-DATE        PIC 9(8).
           05  INVC-EFFECTIVE-DATE-R REDEFINES INVC-EFFECTIVE-DATE.
               10  INVC-YYYY  PIC 9(4).
               10  INVC-MM    PIC 99.
               10  INVC-DD    PIC 99.
           05  INVC-UPDATED-TS            PIC X(26).
           05  INVC-STATUS-CODE           PIC X(3).
           05  INVC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVC-CONTACT-EMAIL         PIC X(80).
           05  INVC-CARGO-CLASS           PIC X(4).
           05  INVC-VOYAGE-REF            PIC X(16).
           05  INVC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVC-FILLER          PIC X(31).
