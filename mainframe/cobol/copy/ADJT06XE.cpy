      * ==================================================================
      * COPYBOOK : ADJT06XE - NORDIC1TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT06XE.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(10).
           05  ADJT-PORT-OF-LOADING       PIC X(5).
           05  ADJT-UPDATED-TS            PIC X(26).
           05  ADJT-SURVEYOR-REF          PIC X(12).
           05  ADJT-STATUS-CODE           PIC X(3).
           05  ADJT-CARGO-CLASS           PIC X(4).
           05  ADJT-COUNTRY-CODE          PIC X(2).
           05  ADJT-APPROVED-FLAG         PIC X.
           05  ADJT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJT-EXPIRY-DATE           PIC 9(8).
           05  ADJT-EXPIRY-DATE-R REDEFINES ADJT-EXPIRY-DATE.
               10  ADJT-YYYY  PIC 9(4).
               10  ADJT-MM    PIC 99.
               10  ADJT-DD    PIC 99.
           05  ADJT-REMARKS               PIC X(120).
           05  ADJT-CANCELLED-FLAG        PIC X.
           05  ADJT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJT-FILLER          PIC X(18).
