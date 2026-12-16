      * ==================================================================
      * COPYBOOK : INVC00F3 - CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC00F3.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(10).
           05  INVC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVC-PRIORITY              PIC S9(9) COMP.
           05  INVC-LIEN-FLAG             PIC X.
           05  INVC-VOYAGE-REF            PIC X(16).
           05  INVC-APPROVED-FLAG         PIC X.
           05  INVC-CREATED-TS            PIC X(26).
           05  INVC-PERIL-CODE            PIC X(4).
           05  INVC-INSURED-NAME          PIC X(60).
           05  INVC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVC-QUANTITY              PIC S9(9) COMP.
           05  INVC-CURRENCY-CODE         PIC X(3).
           05  INVC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVC-FILLER          PIC X(31).
