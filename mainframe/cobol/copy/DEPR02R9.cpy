      * ==================================================================
      * COPYBOOK : DEPR02R9 - NORDIC REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR02R9.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(16).
           05  DEPR-LINE-COUNT            PIC S9(9) COMP.
           05  DEPR-VOYAGE-REF            PIC X(16).
           05  DEPR-INSURED-NAME          PIC X(60).
           05  DEPR-COUNTRY-CODE          PIC X(2).
           05  DEPR-QUANTITY              PIC S9(9) COMP.
           05  DEPR-UPDATED-TS            PIC X(26).
           05  DEPR-APPROVED-FLAG         PIC X.
           05  DEPR-CREATED-TS            PIC X(26).
           05  DEPR-PRIORITY              PIC S9(9) COMP.
           05  DEPR-FILLER          PIC X(37).
