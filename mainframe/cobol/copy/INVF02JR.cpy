      * ==================================================================
      * COPYBOOK : INVF02JR - NORDIC FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF02JR.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(10).
           05  INVF-LINE-COUNT            PIC S9(9) COMP.
           05  INVF-PORT-OF-DISCHARGE     PIC X(5).
           05  INVF-VESSEL-NAME           PIC X(40).
           05  INVF-PERIL-CODE            PIC X(4).
           05  INVF-PRIORITY              PIC S9(9) COMP.
           05  INVF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVF-CANCELLED-FLAG        PIC X.
           05  INVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVF-UPDATED-TS            PIC X(26).
           05  INVF-CARGO-CLASS           PIC X(4).
           05  INVF-QUANTITY              PIC S9(9) COMP.
           05  INVF-PORT-OF-LOADING       PIC X(5).
           05  INVF-FILLER          PIC X(31).
