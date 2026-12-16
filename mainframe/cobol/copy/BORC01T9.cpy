      * ==================================================================
      * COPYBOOK : BORC01T9 - AMER CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC01T9.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(16).
           05  BORC-PRIORITY              PIC S9(9) COMP.
           05  BORC-PORT-OF-LOADING       PIC X(5).
           05  BORC-VOYAGE-REF            PIC X(16).
           05  BORC-SETTLEMENT-DATE       PIC 9(8).
           05  BORC-SETTLEMENT-DATE-R REDEFINES BORC-SETTLEMENT-DATE.
               10  BORC-YYYY  PIC 9(4).
               10  BORC-MM    PIC 99.
               10  BORC-DD    PIC 99.
           05  BORC-REMARKS               PIC X(120).
           05  BORC-CARGO-CLASS           PIC X(4).
           05  BORC-CREATED-TS            PIC X(26).
           05  BORC-COUNTRY-CODE          PIC X(2).
           05  BORC-UPDATED-TS            PIC X(26).
           05  BORC-CURRENCY-CODE         PIC X(3).
           05  BORC-FILLER          PIC X(37).
