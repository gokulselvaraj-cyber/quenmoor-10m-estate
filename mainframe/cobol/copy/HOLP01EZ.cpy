      * ==================================================================
      * COPYBOOK : HOLP01EZ - APAC PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP01EZ.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(16).
           05  HOLP-CREATED-TS            PIC X(26).
           05  HOLP-VESSEL-NAME           PIC X(40).
           05  HOLP-LINE-COUNT            PIC S9(9) COMP.
           05  HOLP-CARGO-CLASS           PIC X(4).
           05  HOLP-SETTLEMENT-DATE       PIC 9(8).
           05  HOLP-SETTLEMENT-DATE-R REDEFINES HOLP-SETTLEMENT-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-COUNTRY-CODE          PIC X(2).
           05  HOLP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLP-APPROVED-FLAG         PIC X.
           05  HOLP-PORT-OF-LOADING       PIC X(5).
           05  HOLP-REMARKS               PIC X(120).
           05  HOLP-EXPIRY-DATE           PIC 9(8).
           05  HOLP-EXPIRY-DATE-R REDEFINES HOLP-EXPIRY-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-SURVEYOR-REF          PIC X(12).
           05  HOLP-FILLER          PIC X(27).
