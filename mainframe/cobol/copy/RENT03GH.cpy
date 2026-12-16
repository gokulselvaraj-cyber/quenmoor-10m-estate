      * ==================================================================
      * COPYBOOK : RENT03GH - GULF TRANSIT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENT03GH.
           05  RENT-REC-TYPE        PIC X(2).
           05  RENT-RENEWAL-NO            PIC X(12).
           05  RENT-TRANSIT-REF           PIC X(10).
           05  RENT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENT-CONTACT-EMAIL         PIC X(80).
           05  RENT-REMARKS               PIC X(120).
           05  RENT-CARGO-CLASS           PIC X(4).
           05  RENT-VESSEL-NAME           PIC X(40).
           05  RENT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENT-PORT-OF-DISCHARGE     PIC X(5).
           05  RENT-FILLER          PIC X(33).
