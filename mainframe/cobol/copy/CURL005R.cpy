      * ==================================================================
      * COPYBOOK : CURL005R - LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL005R.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(10).
           05  CURL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURL-CREATED-BY            PIC X(12).
           05  CURL-STATUS-CODE           PIC X(3).
           05  CURL-CURRENCY-CODE         PIC X(3).
           05  CURL-INSURED-NAME          PIC X(60).
           05  CURL-CONTACT-EMAIL         PIC X(80).
           05  CURL-PORT-OF-DISCHARGE     PIC X(5).
           05  CURL-CARGO-CLASS           PIC X(4).
           05  CURL-FILLER          PIC X(31).
