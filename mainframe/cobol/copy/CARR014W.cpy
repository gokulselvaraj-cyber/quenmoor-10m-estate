      * ==================================================================
      * COPYBOOK : CARR014W - APAC REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR014W.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(16).
           05  CARR-REMARKS               PIC X(120).
           05  CARR-APPROVED-FLAG         PIC X.
           05  CARR-STATUS-CODE           PIC X(3).
           05  CARR-PERIL-CODE            PIC X(4).
           05  CARR-PORT-OF-LOADING       PIC X(5).
           05  CARR-SURVEYOR-REF          PIC X(12).
           05  CARR-VOYAGE-REF            PIC X(16).
           05  CARR-INSURED-NAME          PIC X(60).
           05  CARR-FILLER          PIC X(24).
