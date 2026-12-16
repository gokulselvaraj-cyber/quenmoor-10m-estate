      * ==================================================================
      * COPYBOOK : INVR044F - BALTIC REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR044F.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(10).
           05  INVR-CREATED-BY            PIC X(12).
           05  INVR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVR-COUNTRY-CODE          PIC X(2).
           05  INVR-VESSEL-NAME           PIC X(40).
           05  INVR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVR-UPDATED-TS            PIC X(26).
           05  INVR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVR-LINE-COUNT            PIC S9(9) COMP.
           05  INVR-CANCELLED-FLAG        PIC X.
           05  INVR-SETTLEMENT-DATE       PIC 9(8).
           05  INVR-SETTLEMENT-DATE-R REDEFINES INVR-SETTLEMENT-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-FILLER          PIC X(31).
