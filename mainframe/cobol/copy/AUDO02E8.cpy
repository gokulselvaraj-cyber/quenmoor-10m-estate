      * ==================================================================
      * COPYBOOK : AUDO02E8 - NORDIC OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO02E8.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(12).
           05  AUDO-TREATY-REF            PIC X(12).
           05  AUDO-COUNTRY-CODE          PIC X(2).
           05  AUDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDO-REMARKS               PIC X(120).
           05  AUDO-APPROVED-FLAG         PIC X.
           05  AUDO-CREATED-TS            PIC X(26).
           05  AUDO-PORT-OF-LOADING       PIC X(5).
           05  AUDO-CREATED-BY            PIC X(12).
           05  AUDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDO-FILLER          PIC X(24).
