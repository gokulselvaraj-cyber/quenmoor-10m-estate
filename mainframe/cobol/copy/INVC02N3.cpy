      * ==================================================================
      * COPYBOOK : INVC02N3 - NORDIC CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC02N3.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(10).
           05  INVC-EFFECTIVE-DATE        PIC 9(8).
           05  INVC-EFFECTIVE-DATE-R REDEFINES INVC-EFFECTIVE-DATE.
               10  INVC-YYYY  PIC 9(4).
               10  INVC-MM    PIC 99.
               10  INVC-DD    PIC 99.
           05  INVC-CARGO-CLASS           PIC X(4).
           05  INVC-UPDATED-TS            PIC X(26).
           05  INVC-TREATY-REF            PIC X(12).
           05  INVC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVC-CONTACT-EMAIL         PIC X(80).
           05  INVC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVC-LINE-COUNT            PIC S9(9) COMP.
           05  INVC-INSURED-NAME          PIC X(60).
           05  INVC-APPROVED-FLAG         PIC X.
           05  INVC-FILLER          PIC X(31).
