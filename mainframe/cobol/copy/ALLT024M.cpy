      * ==================================================================
      * COPYBOOK : ALLT024M - AMER TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT024M.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(12).
           05  ALLT-APPROVED-FLAG         PIC X.
           05  ALLT-QUANTITY              PIC S9(9) COMP.
           05  ALLT-PORT-OF-LOADING       PIC X(5).
           05  ALLT-EXPIRY-DATE           PIC 9(8).
           05  ALLT-EXPIRY-DATE-R REDEFINES ALLT-EXPIRY-DATE.
               10  ALLT-YYYY  PIC 9(4).
               10  ALLT-MM    PIC 99.
               10  ALLT-DD    PIC 99.
           05  ALLT-VOYAGE-REF            PIC X(16).
           05  ALLT-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLT-VESSEL-NAME           PIC X(40).
           05  ALLT-FILLER          PIC X(38).
