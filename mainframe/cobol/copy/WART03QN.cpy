      * ==================================================================
      * COPYBOOK : WART03QN - GULF TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART03QN.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(10).
           05  WART-PRIORITY              PIC S9(9) COMP.
           05  WART-LINE-COUNT            PIC S9(9) COMP.
           05  WART-TREATY-REF            PIC X(12).
           05  WART-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WART-VOYAGE-REF            PIC X(16).
           05  WART-CREATED-TS            PIC X(26).
           05  WART-UPDATED-TS            PIC X(26).
           05  WART-CURRENCY-CODE         PIC X(3).
           05  WART-FILLER          PIC X(39).
