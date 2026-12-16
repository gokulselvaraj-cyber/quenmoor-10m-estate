      * ==================================================================
      * COPYBOOK : REFS0607 - APAC1STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS0607.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(16).
           05  REFS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFS-SURVEYOR-REF          PIC X(12).
           05  REFS-CREATED-BY            PIC X(12).
           05  REFS-REMARKS               PIC X(120).
           05  REFS-CONTACT-EMAIL         PIC X(80).
           05  REFS-TREATY-REF            PIC X(12).
           05  REFS-CANCELLED-FLAG        PIC X.
           05  REFS-COUNTRY-CODE          PIC X(2).
           05  REFS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFS-SETTLEMENT-DATE       PIC 9(8).
           05  REFS-SETTLEMENT-DATE-R REDEFINES REFS-SETTLEMENT-DATE.
               10  REFS-YYYY  PIC 9(4).
               10  REFS-MM    PIC 99.
               10  REFS-DD    PIC 99.
           05  REFS-EXPIRY-DATE           PIC 9(8).
           05  REFS-EXPIRY-DATE-R REDEFINES REFS-EXPIRY-DATE.
               10  REFS-YYYY  PIC 9(4).
               10  REFS-MM    PIC 99.
               10  REFS-DD    PIC 99.
           05  REFS-UPDATED-TS            PIC X(26).
           05  REFS-FILLER          PIC X(23).
