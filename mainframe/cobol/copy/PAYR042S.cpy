      * ==================================================================
      * COPYBOOK : PAYR042S - BALTIC REINSURANCE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYR042S.
           05  PAYR-REC-TYPE        PIC X(2).
           05  PAYR-PAYMENT-NO            PIC X(12).
           05  PAYR-REINSURANCE-REF       PIC X(16).
           05  PAYR-EXPIRY-DATE           PIC 9(8).
           05  PAYR-EXPIRY-DATE-R REDEFINES PAYR-EXPIRY-DATE.
               10  PAYR-YYYY  PIC 9(4).
               10  PAYR-MM    PIC 99.
               10  PAYR-DD    PIC 99.
           05  PAYR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYR-VESSEL-NAME           PIC X(40).
           05  PAYR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYR-REMARKS               PIC X(120).
           05  PAYR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYR-INSURED-NAME          PIC X(60).
           05  PAYR-STATUS-CODE           PIC X(3).
           05  PAYR-CURRENCY-CODE         PIC X(3).
           05  PAYR-LINE-COUNT            PIC S9(9) COMP.
           05  PAYR-FILLER          PIC X(20).
