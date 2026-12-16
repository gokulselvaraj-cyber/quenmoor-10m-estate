      * ==================================================================
      * COPYBOOK : EXCO03U1 - GULF OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO03U1.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(16).
           05  EXCO-COUNTRY-CODE          PIC X(2).
           05  EXCO-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCO-PERIL-CODE            PIC X(4).
           05  EXCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCO-LIEN-FLAG             PIC X.
           05  EXCO-CARGO-CLASS           PIC X(4).
           05  EXCO-CREATED-TS            PIC X(26).
           05  EXCO-STATUS-CODE           PIC X(3).
           05  EXCO-APPROVED-FLAG         PIC X.
           05  EXCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCO-FILLER          PIC X(17).
