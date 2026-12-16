      * ==================================================================
      * COPYBOOK : COML00KI - EMEA LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML00KI.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(12).
           05  COML-CREATED-TS            PIC X(26).
           05  COML-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COML-REMARKS               PIC X(120).
           05  COML-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COML-CURRENCY-CODE         PIC X(3).
           05  COML-APPROVED-FLAG         PIC X.
           05  COML-UPDATED-TS            PIC X(26).
           05  COML-FILLER          PIC X(34).
