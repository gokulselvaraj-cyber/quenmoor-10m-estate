      * ==================================================================
      * COPYBOOK : ALLT01KM - APAC TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT01KM.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(10).
           05  ALLT-TREATY-REF            PIC X(12).
           05  ALLT-PRIORITY              PIC S9(9) COMP.
           05  ALLT-PERIL-CODE            PIC X(4).
           05  ALLT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLT-COUNTRY-CODE          PIC X(2).
           05  ALLT-CURRENCY-CODE         PIC X(3).
           05  ALLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLT-CANCELLED-FLAG        PIC X.
           05  ALLT-FILLER          PIC X(38).
