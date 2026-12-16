      * ==================================================================
      * COPYBOOK : CONO066M - AMER1OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO066M.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(12).
           05  CONO-LIEN-FLAG             PIC X.
           05  CONO-EFFECTIVE-DATE        PIC 9(8).
           05  CONO-EFFECTIVE-DATE-R REDEFINES CONO-EFFECTIVE-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-PORT-OF-LOADING       PIC X(5).
           05  CONO-STATUS-CODE           PIC X(3).
           05  CONO-TREATY-REF            PIC X(12).
           05  CONO-COUNTRY-CODE          PIC X(2).
           05  CONO-CARGO-CLASS           PIC X(4).
           05  CONO-FILLER          PIC X(38).
