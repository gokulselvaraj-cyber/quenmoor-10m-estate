      * ==================================================================
      * COPYBOOK : RENT07WH - GULF1TRANSIT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENT07WH.
           05  RENT-REC-TYPE        PIC X(2).
           05  RENT-RENEWAL-NO            PIC X(12).
           05  RENT-TRANSIT-REF           PIC X(12).
           05  RENT-APPROVED-FLAG         PIC X.
           05  RENT-REMARKS               PIC X(120).
           05  RENT-VESSEL-NAME           PIC X(40).
           05  RENT-CREATED-TS            PIC X(26).
           05  RENT-TREATY-REF            PIC X(12).
           05  RENT-PRIORITY              PIC S9(9) COMP.
           05  RENT-CARGO-CLASS           PIC X(4).
           05  RENT-LINE-COUNT            PIC S9(9) COMP.
           05  RENT-FILLER          PIC X(33).
