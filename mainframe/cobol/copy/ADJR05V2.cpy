      * ==================================================================
      * COPYBOOK : ADJR05V2 - APAC1REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR05V2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(16).
           05  ADJR-BROKER-REF            PIC X(14).
           05  ADJR-INSURED-NAME          PIC X(60).
           05  ADJR-PERIL-CODE            PIC X(4).
           05  ADJR-CREATED-TS            PIC X(26).
           05  ADJR-PORT-OF-LOADING       PIC X(5).
           05  ADJR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJR-UPDATED-TS            PIC X(26).
           05  ADJR-REMARKS               PIC X(120).
           05  ADJR-FILLER          PIC X(30).
