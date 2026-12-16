      * ==================================================================
      * COPYBOOK : DEPP05Y9 - APAC1PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP05Y9.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(16).
           05  DEPP-STATUS-CODE           PIC X(3).
           05  DEPP-EXPIRY-DATE           PIC 9(8).
           05  DEPP-EXPIRY-DATE-R REDEFINES DEPP-EXPIRY-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-LIEN-FLAG             PIC X.
           05  DEPP-EFFECTIVE-DATE        PIC 9(8).
           05  DEPP-EFFECTIVE-DATE-R REDEFINES DEPP-EFFECTIVE-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-PORT-OF-LOADING       PIC X(5).
           05  DEPP-VESSEL-NAME           PIC X(40).
           05  DEPP-UPDATED-TS            PIC X(26).
           05  DEPP-CREATED-TS            PIC X(26).
           05  DEPP-INSURED-NAME          PIC X(60).
           05  DEPP-TREATY-REF            PIC X(12).
           05  DEPP-APPROVED-FLAG         PIC X.
           05  DEPP-FILLER          PIC X(25).
