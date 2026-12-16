      * ==================================================================
      * COPYBOOK : HOLT00EB - TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT00EB.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(16).
           05  HOLT-SURVEYOR-REF          PIC X(12).
           05  HOLT-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLT-CURRENCY-CODE         PIC X(3).
           05  HOLT-UPDATED-TS            PIC X(26).
           05  HOLT-LINE-COUNT            PIC S9(9) COMP.
           05  HOLT-CREATED-TS            PIC X(26).
           05  HOLT-APPROVED-FLAG         PIC X.
           05  HOLT-TREATY-REF            PIC X(12).
           05  HOLT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLT-VESSEL-NAME           PIC X(40).
           05  HOLT-FILLER          PIC X(27).
