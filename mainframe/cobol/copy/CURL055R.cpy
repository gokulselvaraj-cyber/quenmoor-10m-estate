      * ==================================================================
      * COPYBOOK : CURL055R - EMEA1LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL055R.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(10).
           05  CURL-APPROVED-FLAG         PIC X.
           05  CURL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURL-QUANTITY              PIC S9(9) COMP.
           05  CURL-REMARKS               PIC X(120).
           05  CURL-PORT-OF-LOADING       PIC X(5).
           05  CURL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURL-PRIORITY              PIC S9(9) COMP.
           05  CURL-COUNTRY-CODE          PIC X(2).
           05  CURL-FILLER          PIC X(31).
