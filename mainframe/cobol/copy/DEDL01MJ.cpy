      * ==================================================================
      * COPYBOOK : DEDL01MJ - APAC LIABILITY DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDL01MJ.
           05  DEDL-REC-TYPE        PIC X(2).
           05  DEDL-DEDUCTIBLE-NO         PIC X(12).
           05  DEDL-LIABILITY-REF         PIC X(10).
           05  DEDL-EFFECTIVE-DATE        PIC 9(8).
           05  DEDL-EFFECTIVE-DATE-R REDEFINES DEDL-EFFECTIVE-DATE.
               10  DEDL-YYYY  PIC 9(4).
               10  DEDL-MM    PIC 99.
               10  DEDL-DD    PIC 99.
           05  DEDL-CANCELLED-FLAG        PIC X.
           05  DEDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDL-APPROVED-FLAG         PIC X.
           05  DEDL-VESSEL-NAME           PIC X(40).
           05  DEDL-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDL-QUANTITY              PIC S9(9) COMP.
           05  DEDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDL-BROKER-REF            PIC X(14).
           05  DEDL-TREATY-REF            PIC X(12).
           05  DEDL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDL-FILLER          PIC X(35).
