      * ==================================================================
      * COPYBOOK : DEDM00BV - MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM00BV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(12).
           05  DEDM-CREATED-BY            PIC X(12).
           05  DEDM-CREATED-TS            PIC X(26).
           05  DEDM-LINE-COUNT            PIC S9(9) COMP.
           05  DEDM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDM-UPDATED-TS            PIC X(26).
           05  DEDM-STATUS-CODE           PIC X(3).
           05  DEDM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDM-INSURED-NAME          PIC X(60).
           05  DEDM-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDM-CANCELLED-FLAG        PIC X.
           05  DEDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDM-PRIORITY              PIC S9(9) COMP.
           05  DEDM-FILLER          PIC X(35).
