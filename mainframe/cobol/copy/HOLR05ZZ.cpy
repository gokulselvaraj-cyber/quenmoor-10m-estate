      * ==================================================================
      * COPYBOOK : HOLR05ZZ - APAC1REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR05ZZ.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(16).
           05  HOLR-EXPIRY-DATE           PIC 9(8).
           05  HOLR-EXPIRY-DATE-R REDEFINES HOLR-EXPIRY-DATE.
               10  HOLR-YYYY  PIC 9(4).
               10  HOLR-MM    PIC 99.
               10  HOLR-DD    PIC 99.
           05  HOLR-CREATED-TS            PIC X(26).
           05  HOLR-TREATY-REF            PIC X(12).
           05  HOLR-APPROVED-FLAG         PIC X.
           05  HOLR-CONTACT-EMAIL         PIC X(80).
           05  HOLR-CARGO-CLASS           PIC X(4).
           05  HOLR-PORT-OF-LOADING       PIC X(5).
           05  HOLR-VESSEL-NAME           PIC X(40).
           05  HOLR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLR-FILLER          PIC X(39).
