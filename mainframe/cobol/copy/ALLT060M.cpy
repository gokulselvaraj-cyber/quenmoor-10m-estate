      * ==================================================================
      * COPYBOOK : ALLT060M - APAC1TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT060M.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(16).
           05  ALLT-INSURED-NAME          PIC X(60).
           05  ALLT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLT-LINE-COUNT            PIC S9(9) COMP.
           05  ALLT-UPDATED-TS            PIC X(26).
           05  ALLT-TREATY-REF            PIC X(12).
           05  ALLT-VOYAGE-REF            PIC X(16).
           05  ALLT-PERIL-CODE            PIC X(4).
           05  ALLT-EXPIRY-DATE           PIC 9(8).
           05  ALLT-EXPIRY-DATE-R REDEFINES ALLT-EXPIRY-DATE.
               10  ALLT-YYYY  PIC 9(4).
               10  ALLT-MM    PIC 99.
               10  ALLT-DD    PIC 99.
           05  ALLT-LIEN-FLAG             PIC X.
           05  ALLT-EFFECTIVE-DATE        PIC 9(8).
           05  ALLT-EFFECTIVE-DATE-R REDEFINES ALLT-EFFECTIVE-DATE.
               10  ALLT-YYYY  PIC 9(4).
               10  ALLT-MM    PIC 99.
               10  ALLT-DD    PIC 99.
           05  ALLT-BROKER-REF            PIC X(14).
           05  ALLT-FILLER          PIC X(38).
