      * ==================================================================
      * COPYBOOK : CURL04LR - LEVANT LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL04LR.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(16).
           05  CURL-CREATED-BY            PIC X(12).
           05  CURL-CANCELLED-FLAG        PIC X.
           05  CURL-PRIORITY              PIC S9(9) COMP.
           05  CURL-COUNTRY-CODE          PIC X(2).
           05  CURL-UPDATED-TS            PIC X(26).
           05  CURL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURL-CONTACT-EMAIL         PIC X(80).
           05  CURL-PORT-OF-LOADING       PIC X(5).
           05  CURL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURL-CARGO-CLASS           PIC X(4).
           05  CURL-INSURED-NAME          PIC X(60).
           05  CURL-FILLER          PIC X(31).
