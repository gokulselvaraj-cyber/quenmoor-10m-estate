      * ==================================================================
      * COPYBOOK : TRET08AK - GULF1TRANSIT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRET08AK.
           05  TRET-REC-TYPE        PIC X(2).
           05  TRET-TREATY-NO             PIC X(12).
           05  TRET-TRANSIT-REF           PIC X(12).
           05  TRET-TREATY-REF            PIC X(12).
           05  TRET-REMARKS               PIC X(120).
           05  TRET-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRET-VESSEL-NAME           PIC X(40).
           05  TRET-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TRET-INSURED-NAME          PIC X(60).
           05  TRET-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TRET-FILLER          PIC X(36).
