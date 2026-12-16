      * ==================================================================
      * COPYBOOK : ACCI031M - IBERIA INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI031M.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(10).
           05  ACCI-LINE-COUNT            PIC S9(9) COMP.
           05  ACCI-CANCELLED-FLAG        PIC X.
           05  ACCI-REMARKS               PIC X(120).
           05  ACCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCI-CURRENCY-CODE         PIC X(3).
           05  ACCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCI-INSURED-NAME          PIC X(60).
           05  ACCI-FILLER          PIC X(26).
