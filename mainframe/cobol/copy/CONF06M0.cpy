      * ==================================================================
      * COPYBOOK : CONF06M0 - AMER1FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF06M0.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(16).
           05  CONF-COUNTRY-CODE          PIC X(2).
           05  CONF-UPDATED-TS            PIC X(26).
           05  CONF-CANCELLED-FLAG        PIC X.
           05  CONF-EXPIRY-DATE           PIC 9(8).
           05  CONF-EXPIRY-DATE-R REDEFINES CONF-EXPIRY-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-REMARKS               PIC X(120).
           05  CONF-APPROVED-FLAG         PIC X.
           05  CONF-CREATED-BY            PIC X(12).
           05  CONF-BROKER-REF            PIC X(14).
           05  CONF-INSURED-NAME          PIC X(60).
           05  CONF-FILLER          PIC X(16).
