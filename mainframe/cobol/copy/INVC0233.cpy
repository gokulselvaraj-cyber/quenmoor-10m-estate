      * ==================================================================
      * COPYBOOK : INVC0233 - AMER CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC0233.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(10).
           05  INVC-APPROVED-FLAG         PIC X.
           05  INVC-QUANTITY              PIC S9(9) COMP.
           05  INVC-PORT-OF-DISCHARGE     PIC X(5).
           05  INVC-CREATED-BY            PIC X(12).
           05  INVC-EXPIRY-DATE           PIC 9(8).
           05  INVC-EXPIRY-DATE-R REDEFINES INVC-EXPIRY-DATE.
               10  INVC-YYYY  PIC 9(4).
               10  INVC-MM    PIC 99.
               10  INVC-DD    PIC 99.
           05  INVC-PERIL-CODE            PIC X(4).
           05  INVC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVC-PORT-OF-LOADING       PIC X(5).
           05  INVC-STATUS-CODE           PIC X(3).
           05  INVC-FILLER          PIC X(31).
