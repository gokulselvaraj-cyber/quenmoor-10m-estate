      * ==================================================================
      * COPYBOOK : MANM05PB - APAC1MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM05PB.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(16).
           05  MANM-CANCELLED-FLAG        PIC X.
           05  MANM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANM-CREATED-TS            PIC X(26).
           05  MANM-VESSEL-NAME           PIC X(40).
           05  MANM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANM-PORT-OF-DISCHARGE     PIC X(5).
           05  MANM-REMARKS               PIC X(120).
           05  MANM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANM-FILLER          PIC X(39).
