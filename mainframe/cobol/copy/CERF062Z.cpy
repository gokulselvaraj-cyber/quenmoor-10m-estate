      * ==================================================================
      * COPYBOOK : CERF062Z - APAC1FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF062Z.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(16).
           05  CERF-CANCELLED-FLAG        PIC X.
           05  CERF-EFFECTIVE-DATE        PIC 9(8).
           05  CERF-EFFECTIVE-DATE-R REDEFINES CERF-EFFECTIVE-DATE.
               10  CERF-YYYY  PIC 9(4).
               10  CERF-MM    PIC 99.
               10  CERF-DD    PIC 99.
           05  CERF-CREATED-TS            PIC X(26).
           05  CERF-TREATY-REF            PIC X(12).
           05  CERF-CREATED-BY            PIC X(12).
           05  CERF-QUANTITY              PIC S9(9) COMP.
           05  CERF-LINE-COUNT            PIC S9(9) COMP.
           05  CERF-BROKER-REF            PIC X(14).
           05  CERF-CARGO-CLASS           PIC X(4).
           05  CERF-EXPIRY-DATE           PIC 9(8).
           05  CERF-EXPIRY-DATE-R REDEFINES CERF-EXPIRY-DATE.
               10  CERF-YYYY  PIC 9(4).
               10  CERF-MM    PIC 99.
               10  CERF-DD    PIC 99.
           05  CERF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERF-VESSEL-NAME           PIC X(40).
           05  CERF-FILLER          PIC X(27).
