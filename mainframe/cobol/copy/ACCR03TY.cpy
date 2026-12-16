      * ==================================================================
      * COPYBOOK : ACCR03TY - GULF REINSURANCE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCR03TY.
           05  ACCR-REC-TYPE        PIC X(2).
           05  ACCR-ACCUMULATION-NO       PIC X(12).
           05  ACCR-REINSURANCE-REF       PIC X(16).
           05  ACCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCR-INSURED-NAME          PIC X(60).
           05  ACCR-CURRENCY-CODE         PIC X(3).
           05  ACCR-TREATY-REF            PIC X(12).
           05  ACCR-EXPIRY-DATE           PIC 9(8).
           05  ACCR-EXPIRY-DATE-R REDEFINES ACCR-EXPIRY-DATE.
               10  ACCR-YYYY  PIC 9(4).
               10  ACCR-MM    PIC 99.
               10  ACCR-DD    PIC 99.
           05  ACCR-SETTLEMENT-DATE       PIC 9(8).
           05  ACCR-SETTLEMENT-DATE-R REDEFINES ACCR-SETTLEMENT-DATE.
               10  ACCR-YYYY  PIC 9(4).
               10  ACCR-MM    PIC 99.
               10  ACCR-DD    PIC 99.
           05  ACCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCR-STATUS-CODE           PIC X(3).
           05  ACCR-PRIORITY              PIC S9(9) COMP.
           05  ACCR-FILLER          PIC X(38).
