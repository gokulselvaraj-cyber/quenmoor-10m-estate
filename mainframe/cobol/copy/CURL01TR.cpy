      * ==================================================================
      * COPYBOOK : CURL01TR - AMER LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL01TR.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(10).
           05  CURL-UPDATED-TS            PIC X(26).
           05  CURL-CREATED-TS            PIC X(26).
           05  CURL-VOYAGE-REF            PIC X(16).
           05  CURL-APPROVED-FLAG         PIC X.
           05  CURL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURL-CARGO-CLASS           PIC X(4).
           05  CURL-EFFECTIVE-DATE        PIC 9(8).
           05  CURL-EFFECTIVE-DATE-R REDEFINES CURL-EFFECTIVE-DATE.
               10  CURL-YYYY  PIC 9(4).
               10  CURL-MM    PIC 99.
               10  CURL-DD    PIC 99.
           05  CURL-CURRENCY-CODE         PIC X(3).
           05  CURL-CONTACT-EMAIL         PIC X(80).
           05  CURL-PORT-OF-LOADING       PIC X(5).
           05  CURL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURL-FILLER          PIC X(31).
