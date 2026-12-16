      * ==================================================================
      * COPYBOOK : ALLB027Y - AMER BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB027Y.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(16).
           05  ALLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLB-TREATY-REF            PIC X(12).
           05  ALLB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLB-PRIORITY              PIC S9(9) COMP.
           05  ALLB-CARGO-CLASS           PIC X(4).
           05  ALLB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLB-CANCELLED-FLAG        PIC X.
           05  ALLB-FILLER          PIC X(38).
