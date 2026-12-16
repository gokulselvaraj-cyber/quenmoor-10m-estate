      * ==================================================================
      * COPYBOOK : CERP05UN - APAC1PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP05UN.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(16).
           05  CERP-CONTACT-EMAIL         PIC X(80).
           05  CERP-SETTLEMENT-DATE       PIC 9(8).
           05  CERP-SETTLEMENT-DATE-R REDEFINES CERP-SETTLEMENT-DATE.
               10  CERP-YYYY  PIC 9(4).
               10  CERP-MM    PIC 99.
               10  CERP-DD    PIC 99.
           05  CERP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERP-EXPIRY-DATE           PIC 9(8).
           05  CERP-EXPIRY-DATE-R REDEFINES CERP-EXPIRY-DATE.
               10  CERP-YYYY  PIC 9(4).
               10  CERP-MM    PIC 99.
               10  CERP-DD    PIC 99.
           05  CERP-CARGO-CLASS           PIC X(4).
           05  CERP-BROKER-REF            PIC X(14).
           05  CERP-UPDATED-TS            PIC X(26).
           05  CERP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERP-TREATY-REF            PIC X(12).
           05  CERP-CURRENCY-CODE         PIC X(3).
           05  CERP-FILLER          PIC X(39).
