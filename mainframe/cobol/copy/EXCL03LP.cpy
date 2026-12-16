      * ==================================================================
      * COPYBOOK : EXCL03LP - GULF LIABILITY EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL03LP.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCLUSION-NO          PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(12).
           05  EXCL-CREATED-BY            PIC X(12).
           05  EXCL-TREATY-REF            PIC X(12).
           05  EXCL-CREATED-TS            PIC X(26).
           05  EXCL-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCL-COUNTRY-CODE          PIC X(2).
           05  EXCL-CANCELLED-FLAG        PIC X.
           05  EXCL-PRIORITY              PIC S9(9) COMP.
           05  EXCL-INSURED-NAME          PIC X(60).
           05  EXCL-FILLER          PIC X(29).
