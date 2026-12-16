      * ==================================================================
      * COPYBOOK : INSO07UA - GULF1OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO07UA.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(10).
           05  INSO-VOYAGE-REF            PIC X(16).
           05  INSO-CARGO-CLASS           PIC X(4).
           05  INSO-PERIL-CODE            PIC X(4).
           05  INSO-CREATED-BY            PIC X(12).
           05  INSO-VESSEL-NAME           PIC X(40).
           05  INSO-CURRENCY-CODE         PIC X(3).
           05  INSO-COUNTRY-CODE          PIC X(2).
           05  INSO-FILLER          PIC X(26).
