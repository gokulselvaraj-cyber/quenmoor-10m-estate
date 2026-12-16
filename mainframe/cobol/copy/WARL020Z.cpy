      * ==================================================================
      * COPYBOOK : WARL020Z - AMER LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL020Z.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(10).
           05  WARL-VESSEL-NAME           PIC X(40).
           05  WARL-CARGO-CLASS           PIC X(4).
           05  WARL-PERIL-CODE            PIC X(4).
           05  WARL-PORT-OF-LOADING       PIC X(5).
           05  WARL-CONTACT-EMAIL         PIC X(80).
           05  WARL-SETTLEMENT-DATE       PIC 9(8).
           05  WARL-SETTLEMENT-DATE-R REDEFINES WARL-SETTLEMENT-DATE.
               10  WARL-YYYY  PIC 9(4).
               10  WARL-MM    PIC 99.
               10  WARL-DD    PIC 99.
           05  WARL-COUNTRY-CODE          PIC X(2).
           05  WARL-FILLER          PIC X(27).
