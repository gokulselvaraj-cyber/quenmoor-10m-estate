      * ==================================================================
      * COPYBOOK : WARH05ON - APAC1HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH05ON.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(12).
           05  WARH-SETTLEMENT-DATE       PIC 9(8).
           05  WARH-SETTLEMENT-DATE-R REDEFINES WARH-SETTLEMENT-DATE.
               10  WARH-YYYY  PIC 9(4).
               10  WARH-MM    PIC 99.
               10  WARH-DD    PIC 99.
           05  WARH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARH-PERIL-CODE            PIC X(4).
           05  WARH-SURVEYOR-REF          PIC X(12).
           05  WARH-VESSEL-NAME           PIC X(40).
           05  WARH-BROKER-REF            PIC X(14).
           05  WARH-PORT-OF-DISCHARGE     PIC X(5).
           05  WARH-UPDATED-TS            PIC X(26).
           05  WARH-FILLER          PIC X(39).
