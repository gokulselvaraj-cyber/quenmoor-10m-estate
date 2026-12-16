      * ==================================================================
      * COPYBOOK : DEPS084L - GULF1STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS084L.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(10).
           05  DEPS-QUANTITY              PIC S9(9) COMP.
           05  DEPS-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPS-APPROVED-FLAG         PIC X.
           05  DEPS-EFFECTIVE-DATE        PIC 9(8).
           05  DEPS-EFFECTIVE-DATE-R REDEFINES DEPS-EFFECTIVE-DATE.
               10  DEPS-YYYY  PIC 9(4).
               10  DEPS-MM    PIC 99.
               10  DEPS-DD    PIC 99.
           05  DEPS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPS-VOYAGE-REF            PIC X(16).
           05  DEPS-CURRENCY-CODE         PIC X(3).
           05  DEPS-EXPIRY-DATE           PIC 9(8).
           05  DEPS-EXPIRY-DATE-R REDEFINES DEPS-EXPIRY-DATE.
               10  DEPS-YYYY  PIC 9(4).
               10  DEPS-MM    PIC 99.
               10  DEPS-DD    PIC 99.
           05  DEPS-TREATY-REF            PIC X(12).
           05  DEPS-INSURED-NAME          PIC X(60).
           05  DEPS-COUNTRY-CODE          PIC X(2).
           05  DEPS-FILLER          PIC X(37).
