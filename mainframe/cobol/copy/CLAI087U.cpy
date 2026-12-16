      * ==================================================================
      * COPYBOOK : CLAI087U - GULF1INLAND CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI087U.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAUSE-NO             PIC X(12).
           05  CLAI-INLAND-REF            PIC X(12).
           05  CLAI-REMARKS               PIC X(120).
           05  CLAI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAI-UPDATED-TS            PIC X(26).
           05  CLAI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAI-CURRENCY-CODE         PIC X(3).
           05  CLAI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAI-STATUS-CODE           PIC X(3).
           05  CLAI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-SETTLEMENT-DATE       PIC 9(8).
           05  CLAI-SETTLEMENT-DATE-R REDEFINES CLAI-SETTLEMENT-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-CREATED-TS            PIC X(26).
           05  CLAI-FILLER          PIC X(34).
