      * ==================================================================
      * COPYBOOK : ADJR07J2 - IBERIA1REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR07J2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(12).
           05  ADJR-COUNTRY-CODE          PIC X(2).
           05  ADJR-REMARKS               PIC X(120).
           05  ADJR-VESSEL-NAME           PIC X(40).
           05  ADJR-CREATED-BY            PIC X(12).
           05  ADJR-INSURED-NAME          PIC X(60).
           05  ADJR-CARGO-CLASS           PIC X(4).
           05  ADJR-LIEN-FLAG             PIC X.
           05  ADJR-FILLER          PIC X(30).
