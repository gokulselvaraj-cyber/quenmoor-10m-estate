      * ==================================================================
      * COPYBOOK : ADJR03N2 - GULF REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR03N2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(16).
           05  ADJR-REMARKS               PIC X(120).
           05  ADJR-PERIL-CODE            PIC X(4).
           05  ADJR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJR-CURRENCY-CODE         PIC X(3).
           05  ADJR-VESSEL-NAME           PIC X(40).
           05  ADJR-PORT-OF-LOADING       PIC X(5).
           05  ADJR-CREATED-BY            PIC X(12).
           05  ADJR-FILLER          PIC X(30).
