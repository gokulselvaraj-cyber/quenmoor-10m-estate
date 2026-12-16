      * ==================================================================
      * COPYBOOK : INVC01J3 - APAC CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC01J3.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(12).
           05  INVC-INSURED-NAME          PIC X(60).
           05  INVC-UPDATED-TS            PIC X(26).
           05  INVC-CONTACT-EMAIL         PIC X(80).
           05  INVC-CANCELLED-FLAG        PIC X.
           05  INVC-QUANTITY              PIC S9(9) COMP.
           05  INVC-CREATED-BY            PIC X(12).
           05  INVC-CURRENCY-CODE         PIC X(3).
           05  INVC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVC-VOYAGE-REF            PIC X(16).
           05  INVC-PORT-OF-DISCHARGE     PIC X(5).
           05  INVC-FILLER          PIC X(31).
