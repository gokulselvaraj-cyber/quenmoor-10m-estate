      * ==================================================================
      * COPYBOOK : REFO01BV - APAC OFFSHORE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFO01BV.
           05  REFO-REC-TYPE        PIC X(2).
           05  REFO-REFERRAL-NO           PIC X(12).
           05  REFO-OFFSHORE-REF          PIC X(10).
           05  REFO-INSURED-NAME          PIC X(60).
           05  REFO-BROKER-REF            PIC X(14).
           05  REFO-EFFECTIVE-DATE        PIC 9(8).
           05  REFO-EFFECTIVE-DATE-R REDEFINES REFO-EFFECTIVE-DATE.
               10  REFO-YYYY  PIC 9(4).
               10  REFO-MM    PIC 99.
               10  REFO-DD    PIC 99.
           05  REFO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFO-UPDATED-TS            PIC X(26).
           05  REFO-STATUS-CODE           PIC X(3).
           05  REFO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFO-TREATY-REF            PIC X(12).
           05  REFO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFO-PERIL-CODE            PIC X(4).
           05  REFO-PRIORITY              PIC S9(9) COMP.
           05  REFO-FILLER          PIC X(35).
