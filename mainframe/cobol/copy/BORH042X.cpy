      * ==================================================================
      * COPYBOOK : BORH042X - BALTIC HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH042X.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(12).
           05  BORH-UPDATED-TS            PIC X(26).
           05  BORH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORH-CURRENCY-CODE         PIC X(3).
           05  BORH-CREATED-TS            PIC X(26).
           05  BORH-APPROVED-FLAG         PIC X.
           05  BORH-LINE-COUNT            PIC S9(9) COMP.
           05  BORH-REMARKS               PIC X(120).
           05  BORH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORH-PORT-OF-DISCHARGE     PIC X(5).
           05  BORH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORH-FILLER          PIC X(25).
