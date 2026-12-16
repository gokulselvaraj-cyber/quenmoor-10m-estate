      * ==================================================================
      * COPYBOOK : CURL00PR - EMEA LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL00PR.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(16).
           05  CURL-BROKER-REF            PIC X(14).
           05  CURL-LIEN-FLAG             PIC X.
           05  CURL-LINE-COUNT            PIC S9(9) COMP.
           05  CURL-CURRENCY-CODE         PIC X(3).
           05  CURL-CANCELLED-FLAG        PIC X.
           05  CURL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURL-FILLER          PIC X(31).
