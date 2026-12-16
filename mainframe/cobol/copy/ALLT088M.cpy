      * ==================================================================
      * COPYBOOK : ALLT088M - GULF1TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT088M.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(12).
           05  ALLT-SURVEYOR-REF          PIC X(12).
           05  ALLT-CURRENCY-CODE         PIC X(3).
           05  ALLT-PRIORITY              PIC S9(9) COMP.
           05  ALLT-INSURED-NAME          PIC X(60).
           05  ALLT-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLT-BROKER-REF            PIC X(14).
           05  ALLT-PERIL-CODE            PIC X(4).
           05  ALLT-FILLER          PIC X(38).
