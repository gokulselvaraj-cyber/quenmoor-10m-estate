      * ==================================================================
      * COPYBOOK : RECR03CK - GULF REINSURANCE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR03CK.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECOVERY-NO           PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(12).
           05  RECR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-VESSEL-NAME           PIC X(40).
           05  RECR-COUNTRY-CODE          PIC X(2).
           05  RECR-REMARKS               PIC X(120).
           05  RECR-CURRENCY-CODE         PIC X(3).
           05  RECR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECR-LIEN-FLAG             PIC X.
           05  RECR-CANCELLED-FLAG        PIC X.
           05  RECR-FILLER          PIC X(36).
