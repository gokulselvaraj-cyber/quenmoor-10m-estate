      * ==================================================================
      * COPYBOOK : CURL07DR - IBERIA1LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL07DR.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(16).
           05  CURL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURL-CURRENCY-CODE         PIC X(3).
           05  CURL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURL-UPDATED-TS            PIC X(26).
           05  CURL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURL-PERIL-CODE            PIC X(4).
           05  CURL-COUNTRY-CODE          PIC X(2).
           05  CURL-SURVEYOR-REF          PIC X(12).
           05  CURL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURL-FILLER          PIC X(31).
