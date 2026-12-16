      * ==================================================================
      * COPYBOOK : ROUP05TC - APAC1PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP05TC.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(16).
           05  ROUP-UPDATED-TS            PIC X(26).
           05  ROUP-COUNTRY-CODE          PIC X(2).
           05  ROUP-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUP-VESSEL-NAME           PIC X(40).
           05  ROUP-EXPIRY-DATE           PIC 9(8).
           05  ROUP-EXPIRY-DATE-R REDEFINES ROUP-EXPIRY-DATE.
               10  ROUP-YYYY  PIC 9(4).
               10  ROUP-MM    PIC 99.
               10  ROUP-DD    PIC 99.
           05  ROUP-APPROVED-FLAG         PIC X.
           05  ROUP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUP-FILLER          PIC X(16).
