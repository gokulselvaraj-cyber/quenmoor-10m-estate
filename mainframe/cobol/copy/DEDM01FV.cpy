      * ==================================================================
      * COPYBOOK : DEDM01FV - APAC MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM01FV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(16).
           05  DEDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDM-REMARKS               PIC X(120).
           05  DEDM-CREATED-TS            PIC X(26).
           05  DEDM-LIEN-FLAG             PIC X.
           05  DEDM-COUNTRY-CODE          PIC X(2).
           05  DEDM-CARGO-CLASS           PIC X(4).
           05  DEDM-LINE-COUNT            PIC S9(9) COMP.
           05  DEDM-FILLER          PIC X(35).
