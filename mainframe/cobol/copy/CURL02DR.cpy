      * ==================================================================
      * COPYBOOK : CURL02DR - NORDIC LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL02DR.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(16).
           05  CURL-VOYAGE-REF            PIC X(16).
           05  CURL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURL-PERIL-CODE            PIC X(4).
           05  CURL-STATUS-CODE           PIC X(3).
           05  CURL-COUNTRY-CODE          PIC X(2).
           05  CURL-APPROVED-FLAG         PIC X.
           05  CURL-SETTLEMENT-DATE       PIC 9(8).
           05  CURL-SETTLEMENT-DATE-R REDEFINES CURL-SETTLEMENT-DATE.
               10  CURL-YYYY  PIC 9(4).
               10  CURL-MM    PIC 99.
               10  CURL-DD    PIC 99.
           05  CURL-CONTACT-EMAIL         PIC X(80).
           05  CURL-PRIORITY              PIC S9(9) COMP.
           05  CURL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURL-FILLER          PIC X(31).
