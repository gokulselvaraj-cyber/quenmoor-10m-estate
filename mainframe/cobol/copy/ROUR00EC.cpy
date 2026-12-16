      * ==================================================================
      * COPYBOOK : ROUR00EC - REINSURANCE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUR00EC.
           05  ROUR-REC-TYPE        PIC X(2).
           05  ROUR-ROUTE-NO              PIC X(12).
           05  ROUR-REINSURANCE-REF       PIC X(12).
           05  ROUR-CREATED-BY            PIC X(12).
           05  ROUR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUR-CANCELLED-FLAG        PIC X.
           05  ROUR-REMARKS               PIC X(120).
           05  ROUR-VESSEL-NAME           PIC X(40).
           05  ROUR-QUANTITY              PIC S9(9) COMP.
           05  ROUR-SETTLEMENT-DATE       PIC 9(8).
           05  ROUR-SETTLEMENT-DATE-R REDEFINES ROUR-SETTLEMENT-DATE.
               10  ROUR-YYYY  PIC 9(4).
               10  ROUR-MM    PIC 99.
               10  ROUR-DD    PIC 99.
           05  ROUR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUR-FILLER          PIC X(28).
