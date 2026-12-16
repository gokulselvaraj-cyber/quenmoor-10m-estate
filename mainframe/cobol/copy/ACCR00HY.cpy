      * ==================================================================
      * COPYBOOK : ACCR00HY - REINSURANCE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCR00HY.
           05  ACCR-REC-TYPE        PIC X(2).
           05  ACCR-ACCUMULATION-NO       PIC X(12).
           05  ACCR-REINSURANCE-REF       PIC X(16).
           05  ACCR-COUNTRY-CODE          PIC X(2).
           05  ACCR-TREATY-REF            PIC X(12).
           05  ACCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCR-REMARKS               PIC X(120).
           05  ACCR-CREATED-TS            PIC X(26).
           05  ACCR-PORT-OF-LOADING       PIC X(5).
           05  ACCR-STATUS-CODE           PIC X(3).
           05  ACCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCR-FILLER          PIC X(38).
