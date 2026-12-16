      * ==================================================================
      * COPYBOOK : ENDL00LT - EMEA LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL00LT.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(10).
           05  ENDL-CREATED-TS            PIC X(26).
           05  ENDL-QUANTITY              PIC S9(9) COMP.
           05  ENDL-COUNTRY-CODE          PIC X(2).
           05  ENDL-CURRENCY-CODE         PIC X(3).
           05  ENDL-CANCELLED-FLAG        PIC X.
           05  ENDL-PORT-OF-LOADING       PIC X(5).
           05  ENDL-CREATED-BY            PIC X(12).
           05  ENDL-PRIORITY              PIC S9(9) COMP.
           05  ENDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDL-FILLER          PIC X(33).
