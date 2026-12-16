      * ==================================================================
      * COPYBOOK : WARL084Z - GULF1LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL084Z.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(16).
           05  WARL-REMARKS               PIC X(120).
           05  WARL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARL-COUNTRY-CODE          PIC X(2).
           05  WARL-CANCELLED-FLAG        PIC X.
           05  WARL-CREATED-TS            PIC X(26).
           05  WARL-UPDATED-TS            PIC X(26).
           05  WARL-PERIL-CODE            PIC X(4).
           05  WARL-EFFECTIVE-DATE        PIC 9(8).
           05  WARL-EFFECTIVE-DATE-R REDEFINES WARL-EFFECTIVE-DATE.
               10  WARL-YYYY  PIC 9(4).
               10  WARL-MM    PIC 99.
               10  WARL-DD    PIC 99.
           05  WARL-VESSEL-NAME           PIC X(40).
           05  WARL-STATUS-CODE           PIC X(3).
           05  WARL-PORT-OF-LOADING       PIC X(5).
           05  WARL-FILLER          PIC X(27).
