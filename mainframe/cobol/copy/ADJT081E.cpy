      * ==================================================================
      * COPYBOOK : ADJT081E - GULF1TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT081E.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(10).
           05  ADJT-STATUS-CODE           PIC X(3).
           05  ADJT-VESSEL-NAME           PIC X(40).
           05  ADJT-LINE-COUNT            PIC S9(9) COMP.
           05  ADJT-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJT-REMARKS               PIC X(120).
           05  ADJT-BROKER-REF            PIC X(14).
           05  ADJT-SETTLEMENT-DATE       PIC 9(8).
           05  ADJT-SETTLEMENT-DATE-R REDEFINES ADJT-SETTLEMENT-DATE.
               10  ADJT-YYYY  PIC 9(4).
               10  ADJT-MM    PIC 99.
               10  ADJT-DD    PIC 99.
           05  ADJT-APPROVED-FLAG         PIC X.
           05  ADJT-CURRENCY-CODE         PIC X(3).
           05  ADJT-INSURED-NAME          PIC X(60).
           05  ADJT-PERIL-CODE            PIC X(4).
           05  ADJT-FILLER          PIC X(18).
