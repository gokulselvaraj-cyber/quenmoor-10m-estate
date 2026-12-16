      * ==================================================================
      * COPYBOOK : INVC06J3 - AMER1CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC06J3.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(16).
           05  INVC-EXPIRY-DATE           PIC 9(8).
           05  INVC-EXPIRY-DATE-R REDEFINES INVC-EXPIRY-DATE.
               10  INVC-YYYY  PIC 9(4).
               10  INVC-MM    PIC 99.
               10  INVC-DD    PIC 99.
           05  INVC-LIEN-FLAG             PIC X.
           05  INVC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVC-CARGO-CLASS           PIC X(4).
           05  INVC-VESSEL-NAME           PIC X(40).
           05  INVC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVC-PRIORITY              PIC S9(9) COMP.
           05  INVC-BROKER-REF            PIC X(14).
           05  INVC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVC-CONTACT-EMAIL         PIC X(80).
           05  INVC-FILLER          PIC X(31).
