      * ==================================================================
      * COPYBOOK : INVC07N3 - IBERIA1CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC07N3.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(12).
           05  INVC-SURVEYOR-REF          PIC X(12).
           05  INVC-VESSEL-NAME           PIC X(40).
           05  INVC-CARGO-CLASS           PIC X(4).
           05  INVC-PERIL-CODE            PIC X(4).
           05  INVC-PRIORITY              PIC S9(9) COMP.
           05  INVC-CREATED-BY            PIC X(12).
           05  INVC-PORT-OF-LOADING       PIC X(5).
           05  INVC-FILLER          PIC X(31).
