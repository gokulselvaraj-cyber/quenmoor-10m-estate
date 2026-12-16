      * ==================================================================
      * COPYBOOK : SURC00DS - CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC00DS.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(10).
           05  SURC-TREATY-REF            PIC X(12).
           05  SURC-CURRENCY-CODE         PIC X(3).
           05  SURC-INSURED-NAME          PIC X(60).
           05  SURC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURC-PORT-OF-DISCHARGE     PIC X(5).
           05  SURC-COUNTRY-CODE          PIC X(2).
           05  SURC-PERIL-CODE            PIC X(4).
           05  SURC-CARGO-CLASS           PIC X(4).
           05  SURC-UPDATED-TS            PIC X(26).
           05  SURC-SURVEYOR-REF          PIC X(12).
           05  SURC-VESSEL-NAME           PIC X(40).
           05  SURC-CREATED-TS            PIC X(26).
           05  SURC-FILLER          PIC X(32).
