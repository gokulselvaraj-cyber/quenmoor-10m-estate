      * ==================================================================
      * COPYBOOK : TREO0058 - OFFSHORE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREO0058.
           05  TREO-REC-TYPE        PIC X(2).
           05  TREO-TREATY-NO             PIC X(12).
           05  TREO-OFFSHORE-REF          PIC X(10).
           05  TREO-CREATED-TS            PIC X(26).
           05  TREO-PERIL-CODE            PIC X(4).
           05  TREO-TREATY-REF            PIC X(12).
           05  TREO-CREATED-BY            PIC X(12).
           05  TREO-QUANTITY              PIC S9(9) COMP.
           05  TREO-COUNTRY-CODE          PIC X(2).
           05  TREO-VOYAGE-REF            PIC X(16).
           05  TREO-FILLER          PIC X(36).
