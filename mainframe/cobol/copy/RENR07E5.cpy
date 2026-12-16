      * ==================================================================
      * COPYBOOK : RENR07E5 - IBERIA1REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR07E5.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(12).
           05  RENR-COUNTRY-CODE          PIC X(2).
           05  RENR-PERIL-CODE            PIC X(4).
           05  RENR-TREATY-REF            PIC X(12).
           05  RENR-VOYAGE-REF            PIC X(16).
           05  RENR-CREATED-BY            PIC X(12).
           05  RENR-STATUS-CODE           PIC X(3).
           05  RENR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENR-FILLER          PIC X(21).
