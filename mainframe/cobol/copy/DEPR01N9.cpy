      * ==================================================================
      * COPYBOOK : DEPR01N9 - APAC REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR01N9.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(10).
           05  DEPR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPR-COUNTRY-CODE          PIC X(2).
           05  DEPR-CURRENCY-CODE         PIC X(3).
           05  DEPR-STATUS-CODE           PIC X(3).
           05  DEPR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPR-PRIORITY              PIC S9(9) COMP.
           05  DEPR-FILLER          PIC X(37).
