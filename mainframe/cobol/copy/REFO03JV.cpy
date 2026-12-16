      * ==================================================================
      * COPYBOOK : REFO03JV - GULF OFFSHORE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFO03JV.
           05  REFO-REC-TYPE        PIC X(2).
           05  REFO-REFERRAL-NO           PIC X(12).
           05  REFO-OFFSHORE-REF          PIC X(10).
           05  REFO-SETTLEMENT-DATE       PIC 9(8).
           05  REFO-SETTLEMENT-DATE-R REDEFINES REFO-SETTLEMENT-DATE.
               10  REFO-YYYY  PIC 9(4).
               10  REFO-MM    PIC 99.
               10  REFO-DD    PIC 99.
           05  REFO-UPDATED-TS            PIC X(26).
           05  REFO-CARGO-CLASS           PIC X(4).
           05  REFO-REMARKS               PIC X(120).
           05  REFO-COUNTRY-CODE          PIC X(2).
           05  REFO-TREATY-REF            PIC X(12).
           05  REFO-EFFECTIVE-DATE        PIC 9(8).
           05  REFO-EFFECTIVE-DATE-R REDEFINES REFO-EFFECTIVE-DATE.
               10  REFO-YYYY  PIC 9(4).
               10  REFO-MM    PIC 99.
               10  REFO-DD    PIC 99.
           05  REFO-INSURED-NAME          PIC X(60).
           05  REFO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFO-STATUS-CODE           PIC X(3).
           05  REFO-FILLER          PIC X(35).
