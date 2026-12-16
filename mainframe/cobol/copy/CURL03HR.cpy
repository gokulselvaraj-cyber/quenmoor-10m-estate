      * ==================================================================
      * COPYBOOK : CURL03HR - GULF LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL03HR.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(16).
           05  CURL-REMARKS               PIC X(120).
           05  CURL-APPROVED-FLAG         PIC X.
           05  CURL-SETTLEMENT-DATE       PIC 9(8).
           05  CURL-SETTLEMENT-DATE-R REDEFINES CURL-SETTLEMENT-DATE.
               10  CURL-YYYY  PIC 9(4).
               10  CURL-MM    PIC 99.
               10  CURL-DD    PIC 99.
           05  CURL-LIEN-FLAG             PIC X.
           05  CURL-EFFECTIVE-DATE        PIC 9(8).
           05  CURL-EFFECTIVE-DATE-R REDEFINES CURL-EFFECTIVE-DATE.
               10  CURL-YYYY  PIC 9(4).
               10  CURL-MM    PIC 99.
               10  CURL-DD    PIC 99.
           05  CURL-UPDATED-TS            PIC X(26).
           05  CURL-SURVEYOR-REF          PIC X(12).
           05  CURL-CONTACT-EMAIL         PIC X(80).
           05  CURL-COUNTRY-CODE          PIC X(2).
           05  CURL-PRIORITY              PIC S9(9) COMP.
           05  CURL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURL-FILLER          PIC X(31).
