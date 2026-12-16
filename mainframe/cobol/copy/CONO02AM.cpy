      * ==================================================================
      * COPYBOOK : CONO02AM - NORDIC OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO02AM.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(12).
           05  CONO-UPDATED-TS            PIC X(26).
           05  CONO-VOYAGE-REF            PIC X(16).
           05  CONO-APPROVED-FLAG         PIC X.
           05  CONO-COUNTRY-CODE          PIC X(2).
           05  CONO-VESSEL-NAME           PIC X(40).
           05  CONO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONO-FILLER          PIC X(38).
