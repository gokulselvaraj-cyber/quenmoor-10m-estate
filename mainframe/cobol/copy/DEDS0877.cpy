      * ==================================================================
      * COPYBOOK : DEDS0877 - GULF1STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS0877.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(16).
           05  DEDS-SETTLEMENT-DATE       PIC 9(8).
           05  DEDS-SETTLEMENT-DATE-R REDEFINES DEDS-SETTLEMENT-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDS-TREATY-REF            PIC X(12).
           05  DEDS-REMARKS               PIC X(120).
           05  DEDS-VESSEL-NAME           PIC X(40).
           05  DEDS-BROKER-REF            PIC X(14).
           05  DEDS-LINE-COUNT            PIC S9(9) COMP.
           05  DEDS-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDS-FILLER          PIC X(35).
