      * ==================================================================
      * COPYBOOK : INSR058R - EMEA1REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR058R.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(12).
           05  INSR-PRIORITY              PIC S9(9) COMP.
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-SETTLEMENT-DATE       PIC 9(8).
           05  INSR-SETTLEMENT-DATE-R REDEFINES INSR-SETTLEMENT-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-APPROVED-FLAG         PIC X.
           05  INSR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSR-UPDATED-TS            PIC X(26).
           05  INSR-PERIL-CODE            PIC X(4).
           05  INSR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSR-PORT-OF-DISCHARGE     PIC X(5).
           05  INSR-REMARKS               PIC X(120).
           05  INSR-FILLER          PIC X(19).
