      * ==================================================================
      * COPYBOOK : ACCH07EA - IBERIA1HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH07EA.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(12).
           05  ACCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCH-COUNTRY-CODE          PIC X(2).
           05  ACCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCH-LINE-COUNT            PIC S9(9) COMP.
           05  ACCH-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCH-CANCELLED-FLAG        PIC X.
           05  ACCH-CURRENCY-CODE         PIC X(3).
           05  ACCH-STATUS-CODE           PIC X(3).
           05  ACCH-VESSEL-NAME           PIC X(40).
           05  ACCH-FILLER          PIC X(26).
