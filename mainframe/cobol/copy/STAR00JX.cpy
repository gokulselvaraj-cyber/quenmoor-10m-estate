      * ==================================================================
      * COPYBOOK : STAR00JX - REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR00JX.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(12).
           05  STAR-PORT-OF-DISCHARGE     PIC X(5).
           05  STAR-INSURED-NAME          PIC X(60).
           05  STAR-VESSEL-NAME           PIC X(40).
           05  STAR-COUNTRY-CODE          PIC X(2).
           05  STAR-STATUS-CODE           PIC X(3).
           05  STAR-CURRENCY-CODE         PIC X(3).
           05  STAR-SURVEYOR-REF          PIC X(12).
           05  STAR-CANCELLED-FLAG        PIC X.
           05  STAR-FILLER          PIC X(37).
