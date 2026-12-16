      * ==================================================================
      * COPYBOOK : RECR00KK - EMEA REINSURANCE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR00KK.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECOVERY-NO           PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(12).
           05  RECR-APPROVED-FLAG         PIC X.
           05  RECR-CREATED-BY            PIC X(12).
           05  RECR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECR-VOYAGE-REF            PIC X(16).
           05  RECR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-COUNTRY-CODE          PIC X(2).
           05  RECR-PERIL-CODE            PIC X(4).
           05  RECR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECR-REMARKS               PIC X(120).
           05  RECR-FILLER          PIC X(36).
