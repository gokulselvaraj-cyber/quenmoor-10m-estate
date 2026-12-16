      * ==================================================================
      * COPYBOOK : INVR030F - IBERIA REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR030F.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(10).
           05  INVR-LIEN-FLAG             PIC X.
           05  INVR-CREATED-TS            PIC X(26).
           05  INVR-CREATED-BY            PIC X(12).
           05  INVR-CANCELLED-FLAG        PIC X.
           05  INVR-PERIL-CODE            PIC X(4).
           05  INVR-APPROVED-FLAG         PIC X.
           05  INVR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVR-SETTLEMENT-DATE       PIC 9(8).
           05  INVR-SETTLEMENT-DATE-R REDEFINES INVR-SETTLEMENT-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVR-CARGO-CLASS           PIC X(4).
           05  INVR-PRIORITY              PIC S9(9) COMP.
           05  INVR-VOYAGE-REF            PIC X(16).
           05  INVR-FILLER          PIC X(31).
