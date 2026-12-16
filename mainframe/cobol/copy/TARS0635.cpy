      * ==================================================================
      * COPYBOOK : TARS0635 - APAC1STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS0635.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(12).
           05  TARS-VESSEL-NAME           PIC X(40).
           05  TARS-TREATY-REF            PIC X(12).
           05  TARS-STATUS-CODE           PIC X(3).
           05  TARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARS-PORT-OF-LOADING       PIC X(5).
           05  TARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARS-EXPIRY-DATE           PIC 9(8).
           05  TARS-EXPIRY-DATE-R REDEFINES TARS-EXPIRY-DATE.
               10  TARS-YYYY  PIC 9(4).
               10  TARS-MM    PIC 99.
               10  TARS-DD    PIC 99.
           05  TARS-LIEN-FLAG             PIC X.
           05  TARS-UPDATED-TS            PIC X(26).
           05  TARS-FILLER          PIC X(33).
