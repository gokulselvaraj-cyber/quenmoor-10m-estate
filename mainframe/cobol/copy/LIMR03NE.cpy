      * ==================================================================
      * COPYBOOK : LIMR03NE - GULF REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR03NE.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(12).
           05  LIMR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMR-QUANTITY              PIC S9(9) COMP.
           05  LIMR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMR-EXPIRY-DATE           PIC 9(8).
           05  LIMR-EXPIRY-DATE-R REDEFINES LIMR-EXPIRY-DATE.
               10  LIMR-YYYY  PIC 9(4).
               10  LIMR-MM    PIC 99.
               10  LIMR-DD    PIC 99.
           05  LIMR-VESSEL-NAME           PIC X(40).
           05  LIMR-PRIORITY              PIC S9(9) COMP.
           05  LIMR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMR-INSURED-NAME          PIC X(60).
           05  LIMR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMR-CANCELLED-FLAG        PIC X.
           05  LIMR-CURRENCY-CODE         PIC X(3).
           05  LIMR-APPROVED-FLAG         PIC X.
           05  LIMR-FILLER          PIC X(18).
