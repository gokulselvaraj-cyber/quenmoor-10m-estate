      * ==================================================================
      * COPYBOOK : BORM00SL - EMEA MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM00SL.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(16).
           05  BORM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORM-PERIL-CODE            PIC X(4).
           05  BORM-PRIORITY              PIC S9(9) COMP.
           05  BORM-SURVEYOR-REF          PIC X(12).
           05  BORM-TREATY-REF            PIC X(12).
           05  BORM-VESSEL-NAME           PIC X(40).
           05  BORM-CURRENCY-CODE         PIC X(3).
           05  BORM-FILLER          PIC X(37).
