      * ==================================================================
      * COPYBOOK : CERL04SB - LEVANT LIABILITY CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERL04SB.
           05  CERL-REC-TYPE        PIC X(2).
           05  CERL-CERTIFICATE-NO        PIC X(12).
           05  CERL-LIABILITY-REF         PIC X(10).
           05  CERL-LIEN-FLAG             PIC X.
           05  CERL-UPDATED-TS            PIC X(26).
           05  CERL-PORT-OF-DISCHARGE     PIC X(5).
           05  CERL-REMARKS               PIC X(120).
           05  CERL-CANCELLED-FLAG        PIC X.
           05  CERL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERL-STATUS-CODE           PIC X(3).
           05  CERL-INSURED-NAME          PIC X(60).
           05  CERL-FILLER          PIC X(27).
