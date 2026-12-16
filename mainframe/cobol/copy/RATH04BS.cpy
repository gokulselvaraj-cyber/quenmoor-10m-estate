      * ==================================================================
      * COPYBOOK : RATH04BS - BALTIC HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH04BS.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(12).
           05  RATH-VESSEL-NAME           PIC X(40).
           05  RATH-PORT-OF-LOADING       PIC X(5).
           05  RATH-PERIL-CODE            PIC X(4).
           05  RATH-PORT-OF-DISCHARGE     PIC X(5).
           05  RATH-CREATED-BY            PIC X(12).
           05  RATH-UPDATED-TS            PIC X(26).
           05  RATH-SETTLEMENT-DATE       PIC 9(8).
           05  RATH-SETTLEMENT-DATE-R REDEFINES RATH-SETTLEMENT-DATE.
               10  RATH-YYYY  PIC 9(4).
               10  RATH-MM    PIC 99.
               10  RATH-DD    PIC 99.
           05  RATH-REMARKS               PIC X(120).
           05  RATH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATH-CARGO-CLASS           PIC X(4).
           05  RATH-FILLER          PIC X(32).
