      * ==================================================================
      * COPYBOOK : DOCP0810 - GULF1PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP0810.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(16).
           05  DOCP-SETTLEMENT-DATE       PIC 9(8).
           05  DOCP-SETTLEMENT-DATE-R REDEFINES DOCP-SETTLEMENT-DATE.
               10  DOCP-YYYY  PIC 9(4).
               10  DOCP-MM    PIC 99.
               10  DOCP-DD    PIC 99.
           05  DOCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCP-PORT-OF-LOADING       PIC X(5).
           05  DOCP-CREATED-TS            PIC X(26).
           05  DOCP-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCP-CREATED-BY            PIC X(12).
           05  DOCP-UPDATED-TS            PIC X(26).
           05  DOCP-TREATY-REF            PIC X(12).
           05  DOCP-CANCELLED-FLAG        PIC X.
           05  DOCP-CURRENCY-CODE         PIC X(3).
           05  DOCP-FILLER          PIC X(28).
