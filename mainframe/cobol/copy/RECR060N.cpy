      * ==================================================================
      * COPYBOOK : RECR060N - APAC1REINSURANCE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR060N.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECONCILIATION-NO     PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(12).
           05  RECR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECR-VESSEL-NAME           PIC X(40).
           05  RECR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-VOYAGE-REF            PIC X(16).
           05  RECR-TREATY-REF            PIC X(12).
           05  RECR-PRIORITY              PIC S9(9) COMP.
           05  RECR-PERIL-CODE            PIC X(4).
           05  RECR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECR-CREATED-TS            PIC X(26).
           05  RECR-FILLER          PIC X(39).
