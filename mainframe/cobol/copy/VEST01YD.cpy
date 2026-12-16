      * ==================================================================
      * COPYBOOK : VEST01YD - AMER TRANSIT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VEST01YD.
           05  VEST-REC-TYPE        PIC X(2).
           05  VEST-VESSEL-NO             PIC X(12).
           05  VEST-TRANSIT-REF           PIC X(10).
           05  VEST-VOYAGE-REF            PIC X(16).
           05  VEST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VEST-CREATED-TS            PIC X(26).
           05  VEST-PRIORITY              PIC S9(9) COMP.
           05  VEST-CANCELLED-FLAG        PIC X.
           05  VEST-VESSEL-NAME           PIC X(40).
           05  VEST-SURVEYOR-REF          PIC X(12).
           05  VEST-TREATY-REF            PIC X(12).
           05  VEST-FILLER          PIC X(29).
