      * ==================================================================
      * COPYBOOK : BORR01ML - APAC REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR01ML.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(10).
           05  BORR-BROKER-REF            PIC X(14).
           05  BORR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORR-REMARKS               PIC X(120).
           05  BORR-LINE-COUNT            PIC S9(9) COMP.
           05  BORR-PORT-OF-LOADING       PIC X(5).
           05  BORR-CANCELLED-FLAG        PIC X.
           05  BORR-STATUS-CODE           PIC X(3).
           05  BORR-TREATY-REF            PIC X(12).
           05  BORR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORR-COUNTRY-CODE          PIC X(2).
           05  BORR-UPDATED-TS            PIC X(26).
           05  BORR-FILLER          PIC X(37).
