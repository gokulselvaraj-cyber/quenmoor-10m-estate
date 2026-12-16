      * ==================================================================
      * COPYBOOK : DEPP0869 - GULF1PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP0869.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(16).
           05  DEPP-CREATED-TS            PIC X(26).
           05  DEPP-CANCELLED-FLAG        PIC X.
           05  DEPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPP-INSURED-NAME          PIC X(60).
           05  DEPP-CARGO-CLASS           PIC X(4).
           05  DEPP-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPP-COUNTRY-CODE          PIC X(2).
           05  DEPP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPP-APPROVED-FLAG         PIC X.
           05  DEPP-FILLER          PIC X(25).
