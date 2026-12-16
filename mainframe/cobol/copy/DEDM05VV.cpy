      * ==================================================================
      * COPYBOOK : DEDM05VV - APAC1MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM05VV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(12).
           05  DEDM-STATUS-CODE           PIC X(3).
           05  DEDM-CANCELLED-FLAG        PIC X.
           05  DEDM-PERIL-CODE            PIC X(4).
           05  DEDM-VESSEL-NAME           PIC X(40).
           05  DEDM-CONTACT-EMAIL         PIC X(80).
           05  DEDM-UPDATED-TS            PIC X(26).
           05  DEDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDM-BROKER-REF            PIC X(14).
           05  DEDM-FILLER          PIC X(35).
