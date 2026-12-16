      * ==================================================================
      * COPYBOOK : INVC04V3 - LEVANT CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC04V3.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(12).
           05  INVC-LIEN-FLAG             PIC X.
           05  INVC-COUNTRY-CODE          PIC X(2).
           05  INVC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVC-INSURED-NAME          PIC X(60).
           05  INVC-SURVEYOR-REF          PIC X(12).
           05  INVC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVC-BROKER-REF            PIC X(14).
           05  INVC-CANCELLED-FLAG        PIC X.
           05  INVC-LINE-COUNT            PIC S9(9) COMP.
           05  INVC-CONTACT-EMAIL         PIC X(80).
           05  INVC-FILLER          PIC X(31).
