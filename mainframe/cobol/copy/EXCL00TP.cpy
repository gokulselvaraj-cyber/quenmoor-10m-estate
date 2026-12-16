      * ==================================================================
      * COPYBOOK : EXCL00TP - EMEA LIABILITY EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL00TP.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCLUSION-NO          PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(16).
           05  EXCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCL-CARGO-CLASS           PIC X(4).
           05  EXCL-REMARKS               PIC X(120).
           05  EXCL-SURVEYOR-REF          PIC X(12).
           05  EXCL-VOYAGE-REF            PIC X(16).
           05  EXCL-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCL-CREATED-TS            PIC X(26).
           05  EXCL-FILLER          PIC X(29).
