      * ==================================================================
      * COPYBOOK : DEDP060V - APAC1PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP060V.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(10).
           05  DEDP-STATUS-CODE           PIC X(3).
           05  DEDP-COUNTRY-CODE          PIC X(2).
           05  DEDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDP-BROKER-REF            PIC X(14).
           05  DEDP-CANCELLED-FLAG        PIC X.
           05  DEDP-REMARKS               PIC X(120).
           05  DEDP-VESSEL-NAME           PIC X(40).
           05  DEDP-FILLER          PIC X(23).
