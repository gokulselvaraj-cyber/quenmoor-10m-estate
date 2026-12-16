      * ==================================================================
      * COPYBOOK : INCC01ND - APAC CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC01ND.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(16).
           05  INCC-UPDATED-TS            PIC X(26).
           05  INCC-CREATED-TS            PIC X(26).
           05  INCC-TREATY-REF            PIC X(12).
           05  INCC-CURRENCY-CODE         PIC X(3).
           05  INCC-PORT-OF-LOADING       PIC X(5).
           05  INCC-CARGO-CLASS           PIC X(4).
           05  INCC-QUANTITY              PIC S9(9) COMP.
           05  INCC-PERIL-CODE            PIC X(4).
           05  INCC-VESSEL-NAME           PIC X(40).
           05  INCC-EFFECTIVE-DATE        PIC 9(8).
           05  INCC-EFFECTIVE-DATE-R REDEFINES INCC-EFFECTIVE-DATE.
               10  INCC-YYYY  PIC 9(4).
               10  INCC-MM    PIC 99.
               10  INCC-DD    PIC 99.
           05  INCC-SURVEYOR-REF          PIC X(12).
           05  INCC-FILLER          PIC X(17).
