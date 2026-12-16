      * ==================================================================
      * COPYBOOK : CERL05WB - APAC1LIABILITY CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERL05WB.
           05  CERL-REC-TYPE        PIC X(2).
           05  CERL-CERTIFICATE-NO        PIC X(12).
           05  CERL-LIABILITY-REF         PIC X(16).
           05  CERL-COUNTRY-CODE          PIC X(2).
           05  CERL-CURRENCY-CODE         PIC X(3).
           05  CERL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERL-VESSEL-NAME           PIC X(40).
           05  CERL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERL-PERIL-CODE            PIC X(4).
           05  CERL-LINE-COUNT            PIC S9(9) COMP.
           05  CERL-TREATY-REF            PIC X(12).
           05  CERL-UPDATED-TS            PIC X(26).
           05  CERL-INSURED-NAME          PIC X(60).
           05  CERL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERL-CREATED-TS            PIC X(26).
           05  CERL-FILLER          PIC X(27).
