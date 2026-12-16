      * ==================================================================
      * COPYBOOK : CARI02KK - NORDIC INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI02KK.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(10).
           05  CARI-PERIL-CODE            PIC X(4).
           05  CARI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARI-QUANTITY              PIC S9(9) COMP.
           05  CARI-APPROVED-FLAG         PIC X.
           05  CARI-CANCELLED-FLAG        PIC X.
           05  CARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARI-EXPIRY-DATE           PIC 9(8).
           05  CARI-EXPIRY-DATE-R REDEFINES CARI-EXPIRY-DATE.
               10  CARI-YYYY  PIC 9(4).
               10  CARI-MM    PIC 99.
               10  CARI-DD    PIC 99.
           05  CARI-INSURED-NAME          PIC X(60).
           05  CARI-CONTACT-EMAIL         PIC X(80).
           05  CARI-UPDATED-TS            PIC X(26).
           05  CARI-COUNTRY-CODE          PIC X(2).
           05  CARI-FILLER          PIC X(36).
