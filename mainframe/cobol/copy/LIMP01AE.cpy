      * ==================================================================
      * COPYBOOK : LIMP01AE - APAC PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP01AE.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(16).
           05  LIMP-PERIL-CODE            PIC X(4).
           05  LIMP-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMP-EFFECTIVE-DATE        PIC 9(8).
           05  LIMP-EFFECTIVE-DATE-R REDEFINES LIMP-EFFECTIVE-DATE.
               10  LIMP-YYYY  PIC 9(4).
               10  LIMP-MM    PIC 99.
               10  LIMP-DD    PIC 99.
           05  LIMP-STATUS-CODE           PIC X(3).
           05  LIMP-CURRENCY-CODE         PIC X(3).
           05  LIMP-REMARKS               PIC X(120).
           05  LIMP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMP-FILLER          PIC X(30).
