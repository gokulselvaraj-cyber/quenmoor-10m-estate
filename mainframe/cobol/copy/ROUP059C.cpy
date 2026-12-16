      * ==================================================================
      * COPYBOOK : ROUP059C - EMEA1PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP059C.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(10).
           05  ROUP-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUP-EXPIRY-DATE           PIC 9(8).
           05  ROUP-EXPIRY-DATE-R REDEFINES ROUP-EXPIRY-DATE.
               10  ROUP-YYYY  PIC 9(4).
               10  ROUP-MM    PIC 99.
               10  ROUP-DD    PIC 99.
           05  ROUP-CREATED-TS            PIC X(26).
           05  ROUP-PERIL-CODE            PIC X(4).
           05  ROUP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUP-CARGO-CLASS           PIC X(4).
           05  ROUP-INSURED-NAME          PIC X(60).
           05  ROUP-FILLER          PIC X(16).
