      * ==================================================================
      * COPYBOOK : INVC04B3 - BALTIC CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC04B3.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(12).
           05  INVC-BROKER-REF            PIC X(14).
           05  INVC-VESSEL-NAME           PIC X(40).
           05  INVC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVC-EXPIRY-DATE           PIC 9(8).
           05  INVC-EXPIRY-DATE-R REDEFINES INVC-EXPIRY-DATE.
               10  INVC-YYYY  PIC 9(4).
               10  INVC-MM    PIC 99.
               10  INVC-DD    PIC 99.
           05  INVC-CREATED-BY            PIC X(12).
           05  INVC-INSURED-NAME          PIC X(60).
           05  INVC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVC-EFFECTIVE-DATE        PIC 9(8).
           05  INVC-EFFECTIVE-DATE-R REDEFINES INVC-EFFECTIVE-DATE.
               10  INVC-YYYY  PIC 9(4).
               10  INVC-MM    PIC 99.
               10  INVC-DD    PIC 99.
           05  INVC-CONTACT-EMAIL         PIC X(80).
           05  INVC-PRIORITY              PIC S9(9) COMP.
           05  INVC-SURVEYOR-REF          PIC X(12).
           05  INVC-FILLER          PIC X(31).
