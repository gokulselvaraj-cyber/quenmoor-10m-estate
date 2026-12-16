      * ==================================================================
      * COPYBOOK : EXCL05QF - APAC1LIABILITY EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL05QF.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCESS-NO             PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(12).
           05  EXCL-TREATY-REF            PIC X(12).
           05  EXCL-CREATED-BY            PIC X(12).
           05  EXCL-VOYAGE-REF            PIC X(16).
           05  EXCL-APPROVED-FLAG         PIC X.
           05  EXCL-PORT-OF-LOADING       PIC X(5).
           05  EXCL-EFFECTIVE-DATE        PIC 9(8).
           05  EXCL-EFFECTIVE-DATE-R REDEFINES EXCL-EFFECTIVE-DATE.
               10  EXCL-YYYY  PIC 9(4).
               10  EXCL-MM    PIC 99.
               10  EXCL-DD    PIC 99.
           05  EXCL-LIEN-FLAG             PIC X.
           05  EXCL-CURRENCY-CODE         PIC X(3).
           05  EXCL-FILLER          PIC X(31).
