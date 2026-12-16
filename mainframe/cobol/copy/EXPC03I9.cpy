      * ==================================================================
      * COPYBOOK : EXPC03I9 - GULF CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC03I9.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(16).
           05  EXPC-PERIL-CODE            PIC X(4).
           05  EXPC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPC-BROKER-REF            PIC X(14).
           05  EXPC-CARGO-CLASS           PIC X(4).
           05  EXPC-STATUS-CODE           PIC X(3).
           05  EXPC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPC-COUNTRY-CODE          PIC X(2).
           05  EXPC-FILLER          PIC X(25).
