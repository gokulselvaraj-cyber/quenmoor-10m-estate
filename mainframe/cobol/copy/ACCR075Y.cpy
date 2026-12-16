      * ==================================================================
      * COPYBOOK : ACCR075Y - NORDIC1REINSURANCE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCR075Y.
           05  ACCR-REC-TYPE        PIC X(2).
           05  ACCR-ACCUMULATION-NO       PIC X(12).
           05  ACCR-REINSURANCE-REF       PIC X(12).
           05  ACCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCR-PERIL-CODE            PIC X(4).
           05  ACCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCR-STATUS-CODE           PIC X(3).
           05  ACCR-VOYAGE-REF            PIC X(16).
           05  ACCR-SETTLEMENT-DATE       PIC 9(8).
           05  ACCR-SETTLEMENT-DATE-R REDEFINES ACCR-SETTLEMENT-DATE.
               10  ACCR-YYYY  PIC 9(4).
               10  ACCR-MM    PIC 99.
               10  ACCR-DD    PIC 99.
           05  ACCR-CREATED-BY            PIC X(12).
           05  ACCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCR-REMARKS               PIC X(120).
           05  ACCR-FILLER          PIC X(38).
