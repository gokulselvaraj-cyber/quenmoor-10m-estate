      * ==================================================================
      * COPYBOOK : INVR080F - GULF1REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR080F.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(16).
           05  INVR-QUANTITY              PIC S9(9) COMP.
           05  INVR-CANCELLED-FLAG        PIC X.
           05  INVR-EXPIRY-DATE           PIC 9(8).
           05  INVR-EXPIRY-DATE-R REDEFINES INVR-EXPIRY-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVR-CURRENCY-CODE         PIC X(3).
           05  INVR-PORT-OF-DISCHARGE     PIC X(5).
           05  INVR-VESSEL-NAME           PIC X(40).
           05  INVR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVR-CARGO-CLASS           PIC X(4).
           05  INVR-CREATED-TS            PIC X(26).
           05  INVR-FILLER          PIC X(31).
