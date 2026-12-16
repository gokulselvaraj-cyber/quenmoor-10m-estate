      * ==================================================================
      * COPYBOOK : ALLP021A - AMER PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP021A.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(16).
           05  ALLP-SURVEYOR-REF          PIC X(12).
           05  ALLP-COUNTRY-CODE          PIC X(2).
           05  ALLP-CONTACT-EMAIL         PIC X(80).
           05  ALLP-VOYAGE-REF            PIC X(16).
           05  ALLP-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLP-EFFECTIVE-DATE        PIC 9(8).
           05  ALLP-EFFECTIVE-DATE-R REDEFINES ALLP-EFFECTIVE-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-CREATED-TS            PIC X(26).
           05  ALLP-BROKER-REF            PIC X(14).
           05  ALLP-FILLER          PIC X(38).
