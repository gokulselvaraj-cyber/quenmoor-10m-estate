      * ==================================================================
      * COPYBOOK : INST06B3 - AMER1TRANSIT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST06B3.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSURED-NO            PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-PRIORITY              PIC S9(9) COMP.
           05  INST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-REMARKS               PIC X(120).
           05  INST-CURRENCY-CODE         PIC X(3).
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-VOYAGE-REF            PIC X(16).
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-FILLER          PIC X(31).
