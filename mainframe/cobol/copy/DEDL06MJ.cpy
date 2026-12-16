      * ==================================================================
      * COPYBOOK : DEDL06MJ - AMER1LIABILITY DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDL06MJ.
           05  DEDL-REC-TYPE        PIC X(2).
           05  DEDL-DEDUCTIBLE-NO         PIC X(12).
           05  DEDL-LIABILITY-REF         PIC X(12).
           05  DEDL-PRIORITY              PIC S9(9) COMP.
           05  DEDL-VOYAGE-REF            PIC X(16).
           05  DEDL-QUANTITY              PIC S9(9) COMP.
           05  DEDL-UPDATED-TS            PIC X(26).
           05  DEDL-PERIL-CODE            PIC X(4).
           05  DEDL-BROKER-REF            PIC X(14).
           05  DEDL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDL-APPROVED-FLAG         PIC X.
           05  DEDL-FILLER          PIC X(35).
