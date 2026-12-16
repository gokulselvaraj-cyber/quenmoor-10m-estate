      * ==================================================================
      * COPYBOOK : LIMT05TQ - APAC1TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT05TQ.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(16).
           05  LIMT-EFFECTIVE-DATE        PIC 9(8).
           05  LIMT-EFFECTIVE-DATE-R REDEFINES LIMT-EFFECTIVE-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-COUNTRY-CODE          PIC X(2).
           05  LIMT-PERIL-CODE            PIC X(4).
           05  LIMT-CANCELLED-FLAG        PIC X.
           05  LIMT-BROKER-REF            PIC X(14).
           05  LIMT-UPDATED-TS            PIC X(26).
           05  LIMT-EXPIRY-DATE           PIC 9(8).
           05  LIMT-EXPIRY-DATE-R REDEFINES LIMT-EXPIRY-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-TREATY-REF            PIC X(12).
           05  LIMT-CREATED-BY            PIC X(12).
           05  LIMT-CONTACT-EMAIL         PIC X(80).
           05  LIMT-VESSEL-NAME           PIC X(40).
           05  LIMT-FILLER          PIC X(30).
