      * ==================================================================
      * COPYBOOK : DEDP01KV - APAC PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP01KV.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(16).
           05  DEDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDP-PERIL-CODE            PIC X(4).
           05  DEDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDP-VOYAGE-REF            PIC X(16).
           05  DEDP-COUNTRY-CODE          PIC X(2).
           05  DEDP-CREATED-BY            PIC X(12).
           05  DEDP-CANCELLED-FLAG        PIC X.
           05  DEDP-FILLER          PIC X(23).
