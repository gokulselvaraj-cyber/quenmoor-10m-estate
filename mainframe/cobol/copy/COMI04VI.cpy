      * ==================================================================
      * COPYBOOK : COMI04VI - LEVANT INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI04VI.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(12).
           05  COMI-PRIORITY              PIC S9(9) COMP.
           05  COMI-REMARKS               PIC X(120).
           05  COMI-PORT-OF-DISCHARGE     PIC X(5).
           05  COMI-PERIL-CODE            PIC X(4).
           05  COMI-VESSEL-NAME           PIC X(40).
           05  COMI-TREATY-REF            PIC X(12).
           05  COMI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMI-UPDATED-TS            PIC X(26).
           05  COMI-INSURED-NAME          PIC X(60).
           05  COMI-FILLER          PIC X(22).
