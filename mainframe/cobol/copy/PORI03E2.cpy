      * ==================================================================
      * COPYBOOK : PORI03E2 - GULF INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI03E2.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(10).
           05  PORI-BROKER-REF            PIC X(14).
           05  PORI-SETTLEMENT-DATE       PIC 9(8).
           05  PORI-SETTLEMENT-DATE-R REDEFINES PORI-SETTLEMENT-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-PORT-OF-LOADING       PIC X(5).
           05  PORI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORI-APPROVED-FLAG         PIC X.
           05  PORI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORI-CREATED-TS            PIC X(26).
           05  PORI-UPDATED-TS            PIC X(26).
           05  PORI-FILLER          PIC X(18).
