      * ==================================================================
      * COPYBOOK : BORH07YX - GULF1HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH07YX.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(16).
           05  BORH-QUANTITY              PIC S9(9) COMP.
           05  BORH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORH-TREATY-REF            PIC X(12).
           05  BORH-APPROVED-FLAG         PIC X.
           05  BORH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORH-PERIL-CODE            PIC X(4).
           05  BORH-FILLER          PIC X(25).
