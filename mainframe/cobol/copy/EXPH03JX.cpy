      * ==================================================================
      * COPYBOOK : EXPH03JX - GULF HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH03JX.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(12).
           05  EXPH-CURRENCY-CODE         PIC X(3).
           05  EXPH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPH-UPDATED-TS            PIC X(26).
           05  EXPH-PERIL-CODE            PIC X(4).
           05  EXPH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPH-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPH-REMARKS               PIC X(120).
           05  EXPH-STATUS-CODE           PIC X(3).
           05  EXPH-FILLER          PIC X(37).
