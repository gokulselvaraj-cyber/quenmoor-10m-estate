      * ==================================================================
      * COPYBOOK : RATH00FS - HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH00FS.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(10).
           05  RATH-TREATY-REF            PIC X(12).
           05  RATH-COUNTRY-CODE          PIC X(2).
           05  RATH-UPDATED-TS            PIC X(26).
           05  RATH-EFFECTIVE-DATE        PIC 9(8).
           05  RATH-EFFECTIVE-DATE-R REDEFINES RATH-EFFECTIVE-DATE.
               10  RATH-YYYY  PIC 9(4).
               10  RATH-MM    PIC 99.
               10  RATH-DD    PIC 99.
           05  RATH-VESSEL-NAME           PIC X(40).
           05  RATH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATH-PORT-OF-LOADING       PIC X(5).
           05  RATH-FILLER          PIC X(32).
