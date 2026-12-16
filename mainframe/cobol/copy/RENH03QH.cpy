      * ==================================================================
      * COPYBOOK : RENH03QH - GULF HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH03QH.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(10).
           05  RENH-EFFECTIVE-DATE        PIC 9(8).
           05  RENH-EFFECTIVE-DATE-R REDEFINES RENH-EFFECTIVE-DATE.
               10  RENH-YYYY  PIC 9(4).
               10  RENH-MM    PIC 99.
               10  RENH-DD    PIC 99.
           05  RENH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENH-APPROVED-FLAG         PIC X.
           05  RENH-UPDATED-TS            PIC X(26).
           05  RENH-REMARKS               PIC X(120).
           05  RENH-COUNTRY-CODE          PIC X(2).
           05  RENH-CREATED-BY            PIC X(12).
           05  RENH-CONTACT-EMAIL         PIC X(80).
           05  RENH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENH-FILLER          PIC X(33).
