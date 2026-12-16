      * ==================================================================
      * COPYBOOK : REFI086J - GULF1INLAND REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFI086J.
           05  REFI-REC-TYPE        PIC X(2).
           05  REFI-REFERRAL-NO           PIC X(12).
           05  REFI-INLAND-REF            PIC X(10).
           05  REFI-REMARKS               PIC X(120).
           05  REFI-CONTACT-EMAIL         PIC X(80).
           05  REFI-COUNTRY-CODE          PIC X(2).
           05  REFI-TREATY-REF            PIC X(12).
           05  REFI-QUANTITY              PIC S9(9) COMP.
           05  REFI-INSURED-NAME          PIC X(60).
           05  REFI-SETTLEMENT-DATE       PIC 9(8).
           05  REFI-SETTLEMENT-DATE-R REDEFINES REFI-SETTLEMENT-DATE.
               10  REFI-YYYY  PIC 9(4).
               10  REFI-MM    PIC 99.
               10  REFI-DD    PIC 99.
           05  REFI-STATUS-CODE           PIC X(3).
           05  REFI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFI-PERIL-CODE            PIC X(4).
           05  REFI-EXPIRY-DATE           PIC 9(8).
           05  REFI-EXPIRY-DATE-R REDEFINES REFI-EXPIRY-DATE.
               10  REFI-YYYY  PIC 9(4).
               10  REFI-MM    PIC 99.
               10  REFI-DD    PIC 99.
           05  REFI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFI-FILLER          PIC X(35).
