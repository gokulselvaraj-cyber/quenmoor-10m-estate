      * ==================================================================
      * COPYBOOK : DEPS05WL - APAC1STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS05WL.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(16).
           05  DEPS-TREATY-REF            PIC X(12).
           05  DEPS-EXPIRY-DATE           PIC 9(8).
           05  DEPS-EXPIRY-DATE-R REDEFINES DEPS-EXPIRY-DATE.
               10  DEPS-YYYY  PIC 9(4).
               10  DEPS-MM    PIC 99.
               10  DEPS-DD    PIC 99.
           05  DEPS-PERIL-CODE            PIC X(4).
           05  DEPS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPS-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPS-CANCELLED-FLAG        PIC X.
           05  DEPS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPS-CREATED-BY            PIC X(12).
           05  DEPS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPS-FILLER          PIC X(37).
