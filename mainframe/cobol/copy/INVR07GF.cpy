      * ==================================================================
      * COPYBOOK : INVR07GF - IBERIA1REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR07GF.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(16).
           05  INVR-CREATED-BY            PIC X(12).
           05  INVR-CURRENCY-CODE         PIC X(3).
           05  INVR-UPDATED-TS            PIC X(26).
           05  INVR-SETTLEMENT-DATE       PIC 9(8).
           05  INVR-SETTLEMENT-DATE-R REDEFINES INVR-SETTLEMENT-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVR-VESSEL-NAME           PIC X(40).
           05  INVR-INSURED-NAME          PIC X(60).
           05  INVR-PORT-OF-DISCHARGE     PIC X(5).
           05  INVR-FILLER          PIC X(31).
