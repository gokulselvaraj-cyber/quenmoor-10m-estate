      * ==================================================================
      * COPYBOOK : EXCI02CP - NORDIC INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI02CP.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCI-VOYAGE-REF            PIC X(16).
           05  EXCI-REMARKS               PIC X(120).
           05  EXCI-COUNTRY-CODE          PIC X(2).
           05  EXCI-TREATY-REF            PIC X(12).
           05  EXCI-INSURED-NAME          PIC X(60).
           05  EXCI-PERIL-CODE            PIC X(4).
           05  EXCI-VESSEL-NAME           PIC X(40).
           05  EXCI-FILLER          PIC X(17).
