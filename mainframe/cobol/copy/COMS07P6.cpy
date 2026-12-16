      * ==================================================================
      * COPYBOOK : COMS07P6 - IBERIA1STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS07P6.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(10).
           05  COMS-TREATY-REF            PIC X(12).
           05  COMS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMS-PERIL-CODE            PIC X(4).
           05  COMS-PRIORITY              PIC S9(9) COMP.
           05  COMS-CARGO-CLASS           PIC X(4).
           05  COMS-LINE-COUNT            PIC S9(9) COMP.
           05  COMS-FILLER          PIC X(34).
