      * ==================================================================
      * COPYBOOK : REFI05YJ - APAC1INLAND REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFI05YJ.
           05  REFI-REC-TYPE        PIC X(2).
           05  REFI-REFERRAL-NO           PIC X(12).
           05  REFI-INLAND-REF            PIC X(16).
           05  REFI-CREATED-BY            PIC X(12).
           05  REFI-PORT-OF-LOADING       PIC X(5).
           05  REFI-EXPIRY-DATE           PIC 9(8).
           05  REFI-EXPIRY-DATE-R REDEFINES REFI-EXPIRY-DATE.
               10  REFI-YYYY  PIC 9(4).
               10  REFI-MM    PIC 99.
               10  REFI-DD    PIC 99.
           05  REFI-PERIL-CODE            PIC X(4).
           05  REFI-CONTACT-EMAIL         PIC X(80).
           05  REFI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFI-SETTLEMENT-DATE       PIC 9(8).
           05  REFI-SETTLEMENT-DATE-R REDEFINES REFI-SETTLEMENT-DATE.
               10  REFI-YYYY  PIC 9(4).
               10  REFI-MM    PIC 99.
               10  REFI-DD    PIC 99.
           05  REFI-CURRENCY-CODE         PIC X(3).
           05  REFI-COUNTRY-CODE          PIC X(2).
           05  REFI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFI-INSURED-NAME          PIC X(60).
           05  REFI-APPROVED-FLAG         PIC X.
           05  REFI-FILLER          PIC X(35).
