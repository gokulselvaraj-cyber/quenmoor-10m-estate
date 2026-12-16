      * ==================================================================
      * COPYBOOK : CURL07XR - GULF1LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL07XR.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(10).
           05  CURL-CANCELLED-FLAG        PIC X.
           05  CURL-CREATED-TS            PIC X(26).
           05  CURL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURL-TREATY-REF            PIC X(12).
           05  CURL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURL-LINE-COUNT            PIC S9(9) COMP.
           05  CURL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURL-PORT-OF-LOADING       PIC X(5).
           05  CURL-COUNTRY-CODE          PIC X(2).
           05  CURL-LIEN-FLAG             PIC X.
           05  CURL-EXPIRY-DATE           PIC 9(8).
           05  CURL-EXPIRY-DATE-R REDEFINES CURL-EXPIRY-DATE.
               10  CURL-YYYY  PIC 9(4).
               10  CURL-MM    PIC 99.
               10  CURL-DD    PIC 99.
           05  CURL-FILLER          PIC X(31).
