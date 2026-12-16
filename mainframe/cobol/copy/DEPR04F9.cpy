      * ==================================================================
      * COPYBOOK : DEPR04F9 - BALTIC REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR04F9.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(12).
           05  DEPR-CREATED-BY            PIC X(12).
           05  DEPR-CURRENCY-CODE         PIC X(3).
           05  DEPR-TREATY-REF            PIC X(12).
           05  DEPR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPR-APPROVED-FLAG         PIC X.
           05  DEPR-PRIORITY              PIC S9(9) COMP.
           05  DEPR-PORT-OF-LOADING       PIC X(5).
           05  DEPR-INSURED-NAME          PIC X(60).
           05  DEPR-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPR-CARGO-CLASS           PIC X(4).
           05  DEPR-FILLER          PIC X(37).
