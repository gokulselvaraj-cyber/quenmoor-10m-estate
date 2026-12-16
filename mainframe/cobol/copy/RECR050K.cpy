      * ==================================================================
      * COPYBOOK : RECR050K - EMEA1REINSURANCE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR050K.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECOVERY-NO           PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(10).
           05  RECR-PERIL-CODE            PIC X(4).
           05  RECR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-UPDATED-TS            PIC X(26).
           05  RECR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECR-CURRENCY-CODE         PIC X(3).
           05  RECR-REMARKS               PIC X(120).
           05  RECR-FILLER          PIC X(36).
