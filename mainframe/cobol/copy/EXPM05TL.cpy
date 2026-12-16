      * ==================================================================
      * COPYBOOK : EXPM05TL - APAC1MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM05TL.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(16).
           05  EXPM-PERIL-CODE            PIC X(4).
           05  EXPM-REMARKS               PIC X(120).
           05  EXPM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPM-TREATY-REF            PIC X(12).
           05  EXPM-INSURED-NAME          PIC X(60).
           05  EXPM-UPDATED-TS            PIC X(26).
           05  EXPM-FILLER          PIC X(25).
