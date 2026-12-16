      * ==================================================================
      * COPYBOOK : SURL03ZS - BALTIC LIABILITY SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURL03ZS.
           05  SURL-REC-TYPE        PIC X(2).
           05  SURL-SURVEYOR-NO           PIC X(12).
           05  SURL-LIABILITY-REF         PIC X(10).
           05  SURL-CARGO-CLASS           PIC X(4).
           05  SURL-CREATED-TS            PIC X(26).
           05  SURL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURL-VESSEL-NAME           PIC X(40).
           05  SURL-CANCELLED-FLAG        PIC X.
           05  SURL-SURVEYOR-REF          PIC X(12).
           05  SURL-PERIL-CODE            PIC X(4).
           05  SURL-PORT-OF-LOADING       PIC X(5).
           05  SURL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURL-FILLER          PIC X(32).
