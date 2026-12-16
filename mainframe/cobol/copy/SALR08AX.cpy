      * ==================================================================
      * COPYBOOK : SALR08AX - GULF1REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR08AX.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(12).
           05  SALR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALR-CANCELLED-FLAG        PIC X.
           05  SALR-VOYAGE-REF            PIC X(16).
           05  SALR-PERIL-CODE            PIC X(4).
           05  SALR-UPDATED-TS            PIC X(26).
           05  SALR-FILLER          PIC X(25).
