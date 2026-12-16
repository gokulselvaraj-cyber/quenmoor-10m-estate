      * ==================================================================
      * COPYBOOK : INVR06WF - NORDIC1REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR06WF.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(10).
           05  INVR-CREATED-TS            PIC X(26).
           05  INVR-SETTLEMENT-DATE       PIC 9(8).
           05  INVR-SETTLEMENT-DATE-R REDEFINES INVR-SETTLEMENT-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVR-STATUS-CODE           PIC X(3).
           05  INVR-VOYAGE-REF            PIC X(16).
           05  INVR-CURRENCY-CODE         PIC X(3).
           05  INVR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVR-EXPIRY-DATE           PIC 9(8).
           05  INVR-EXPIRY-DATE-R REDEFINES INVR-EXPIRY-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-UPDATED-TS            PIC X(26).
           05  INVR-FILLER          PIC X(31).
