      * ==================================================================
      * COPYBOOK : CURL06TR - NORDIC1LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL06TR.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(16).
           05  CURL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURL-UPDATED-TS            PIC X(26).
           05  CURL-CREATED-BY            PIC X(12).
           05  CURL-CURRENCY-CODE         PIC X(3).
           05  CURL-STATUS-CODE           PIC X(3).
           05  CURL-REMARKS               PIC X(120).
           05  CURL-PORT-OF-LOADING       PIC X(5).
           05  CURL-SETTLEMENT-DATE       PIC 9(8).
           05  CURL-SETTLEMENT-DATE-R REDEFINES CURL-SETTLEMENT-DATE.
               10  CURL-YYYY  PIC 9(4).
               10  CURL-MM    PIC 99.
               10  CURL-DD    PIC 99.
           05  CURL-APPROVED-FLAG         PIC X.
           05  CURL-FILLER          PIC X(31).
