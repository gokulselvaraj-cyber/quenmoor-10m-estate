      * ==================================================================
      * COPYBOOK : CLAL000U - LIABILITY CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL000U.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAUSE-NO             PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAL-TREATY-REF            PIC X(12).
           05  CLAL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAL-CURRENCY-CODE         PIC X(3).
           05  CLAL-INSURED-NAME          PIC X(60).
           05  CLAL-STATUS-CODE           PIC X(3).
           05  CLAL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAL-FILLER          PIC X(22).
