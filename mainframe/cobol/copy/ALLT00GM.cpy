      * ==================================================================
      * COPYBOOK : ALLT00GM - TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT00GM.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(12).
           05  ALLT-INSURED-NAME          PIC X(60).
           05  ALLT-TREATY-REF            PIC X(12).
           05  ALLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLT-PORT-OF-LOADING       PIC X(5).
           05  ALLT-CANCELLED-FLAG        PIC X.
           05  ALLT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLT-COUNTRY-CODE          PIC X(2).
           05  ALLT-FILLER          PIC X(38).
