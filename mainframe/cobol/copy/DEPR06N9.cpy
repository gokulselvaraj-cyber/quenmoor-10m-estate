      * ==================================================================
      * COPYBOOK : DEPR06N9 - AMER1REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR06N9.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(10).
           05  DEPR-VOYAGE-REF            PIC X(16).
           05  DEPR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPR-CURRENCY-CODE         PIC X(3).
           05  DEPR-CARGO-CLASS           PIC X(4).
           05  DEPR-REMARKS               PIC X(120).
           05  DEPR-PRIORITY              PIC S9(9) COMP.
           05  DEPR-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPR-FILLER          PIC X(37).
