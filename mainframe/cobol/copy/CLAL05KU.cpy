      * ==================================================================
      * COPYBOOK : CLAL05KU - APAC1LIABILITY CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL05KU.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAUSE-NO             PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-COUNTRY-CODE          PIC X(2).
           05  CLAL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAL-PERIL-CODE            PIC X(4).
           05  CLAL-CARGO-CLASS           PIC X(4).
           05  CLAL-VESSEL-NAME           PIC X(40).
           05  CLAL-CONTACT-EMAIL         PIC X(80).
           05  CLAL-UPDATED-TS            PIC X(26).
           05  CLAL-PRIORITY              PIC S9(9) COMP.
           05  CLAL-CREATED-BY            PIC X(12).
           05  CLAL-INSURED-NAME          PIC X(60).
           05  CLAL-EXPIRY-DATE           PIC 9(8).
           05  CLAL-EXPIRY-DATE-R REDEFINES CLAL-EXPIRY-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-TREATY-REF            PIC X(12).
           05  CLAL-FILLER          PIC X(22).
