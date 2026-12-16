      * ==================================================================
      * COPYBOOK : SETL0063 - LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL0063.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(12).
           05  SETL-CURRENCY-CODE         PIC X(3).
           05  SETL-APPROVED-FLAG         PIC X.
           05  SETL-PRIORITY              PIC S9(9) COMP.
           05  SETL-PORT-OF-LOADING       PIC X(5).
           05  SETL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETL-UPDATED-TS            PIC X(26).
           05  SETL-TREATY-REF            PIC X(12).
           05  SETL-FILLER          PIC X(19).
