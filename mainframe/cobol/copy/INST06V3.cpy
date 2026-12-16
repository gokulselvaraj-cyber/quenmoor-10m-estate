      * ==================================================================
      * COPYBOOK : INST06V3 - NORDIC1TRANSIT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST06V3.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSURED-NO            PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-STATUS-CODE           PIC X(3).
           05  INST-APPROVED-FLAG         PIC X.
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-UPDATED-TS            PIC X(26).
           05  INST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INST-PORT-OF-DISCHARGE     PIC X(5).
           05  INST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-FILLER          PIC X(31).
