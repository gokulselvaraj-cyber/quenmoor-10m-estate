      * ==================================================================
      * COPYBOOK : LINT01R6 - AMER TRANSIT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINT01R6.
           05  LINT-REC-TYPE        PIC X(2).
           05  LINT-LINESLIP-NO           PIC X(12).
           05  LINT-TRANSIT-REF           PIC X(12).
           05  LINT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINT-SURVEYOR-REF          PIC X(12).
           05  LINT-REMARKS               PIC X(120).
           05  LINT-COUNTRY-CODE          PIC X(2).
           05  LINT-CREATED-BY            PIC X(12).
           05  LINT-PORT-OF-DISCHARGE     PIC X(5).
           05  LINT-STATUS-CODE           PIC X(3).
           05  LINT-CANCELLED-FLAG        PIC X.
           05  LINT-TREATY-REF            PIC X(12).
           05  LINT-SETTLEMENT-DATE       PIC 9(8).
           05  LINT-SETTLEMENT-DATE-R REDEFINES LINT-SETTLEMENT-DATE.
               10  LINT-YYYY  PIC 9(4).
               10  LINT-MM    PIC 99.
               10  LINT-DD    PIC 99.
           05  LINT-FILLER          PIC X(34).
