      * ==================================================================
      * COPYBOOK : ACCR05HY - EMEA1REINSURANCE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCR05HY.
           05  ACCR-REC-TYPE        PIC X(2).
           05  ACCR-ACCUMULATION-NO       PIC X(12).
           05  ACCR-REINSURANCE-REF       PIC X(12).
           05  ACCR-LINE-COUNT            PIC S9(9) COMP.
           05  ACCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCR-UPDATED-TS            PIC X(26).
           05  ACCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCR-CREATED-TS            PIC X(26).
           05  ACCR-CURRENCY-CODE         PIC X(3).
           05  ACCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCR-FILLER          PIC X(38).
