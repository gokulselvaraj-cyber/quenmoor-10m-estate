      * ==================================================================
      * COPYBOOK : CURL019R - APAC LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL019R.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(16).
           05  CURL-CREATED-TS            PIC X(26).
           05  CURL-CARGO-CLASS           PIC X(4).
           05  CURL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURL-TREATY-REF            PIC X(12).
           05  CURL-CREATED-BY            PIC X(12).
           05  CURL-PORT-OF-DISCHARGE     PIC X(5).
           05  CURL-CANCELLED-FLAG        PIC X.
           05  CURL-VOYAGE-REF            PIC X(16).
           05  CURL-FILLER          PIC X(31).
