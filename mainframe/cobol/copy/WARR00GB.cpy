      * ==================================================================
      * COPYBOOK : WARR00GB - REINSURANCE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARR00GB.
           05  WARR-REC-TYPE        PIC X(2).
           05  WARR-WARRANTY-NO           PIC X(12).
           05  WARR-REINSURANCE-REF       PIC X(16).
           05  WARR-COUNTRY-CODE          PIC X(2).
           05  WARR-APPROVED-FLAG         PIC X.
           05  WARR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARR-PERIL-CODE            PIC X(4).
           05  WARR-TREATY-REF            PIC X(12).
           05  WARR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARR-PRIORITY              PIC S9(9) COMP.
           05  WARR-CARGO-CLASS           PIC X(4).
           05  WARR-UPDATED-TS            PIC X(26).
           05  WARR-FILLER          PIC X(27).
