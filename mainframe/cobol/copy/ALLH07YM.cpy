      * ==================================================================
      * COPYBOOK : ALLH07YM - GULF1HULL ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLH07YM.
           05  ALLH-REC-TYPE        PIC X(2).
           05  ALLH-ALLOCATION-NO         PIC X(12).
           05  ALLH-HULL-REF              PIC X(10).
           05  ALLH-SURVEYOR-REF          PIC X(12).
           05  ALLH-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLH-QUANTITY              PIC S9(9) COMP.
           05  ALLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLH-INSURED-NAME          PIC X(60).
           05  ALLH-CANCELLED-FLAG        PIC X.
           05  ALLH-LINE-COUNT            PIC S9(9) COMP.
           05  ALLH-FILLER          PIC X(38).
