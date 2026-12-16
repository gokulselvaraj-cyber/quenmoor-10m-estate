      * ==================================================================
      * COPYBOOK : RECR05KK - APAC1REINSURANCE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR05KK.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECOVERY-NO           PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(16).
           05  RECR-BROKER-REF            PIC X(14).
           05  RECR-CURRENCY-CODE         PIC X(3).
           05  RECR-COUNTRY-CODE          PIC X(2).
           05  RECR-CANCELLED-FLAG        PIC X.
           05  RECR-VOYAGE-REF            PIC X(16).
           05  RECR-PORT-OF-DISCHARGE     PIC X(5).
           05  RECR-REMARKS               PIC X(120).
           05  RECR-INSURED-NAME          PIC X(60).
           05  RECR-VESSEL-NAME           PIC X(40).
           05  RECR-CREATED-BY            PIC X(12).
           05  RECR-LINE-COUNT            PIC S9(9) COMP.
           05  RECR-FILLER          PIC X(36).
