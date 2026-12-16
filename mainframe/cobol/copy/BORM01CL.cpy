      * ==================================================================
      * COPYBOOK : BORM01CL - APAC MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM01CL.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(12).
           05  BORM-PERIL-CODE            PIC X(4).
           05  BORM-PORT-OF-DISCHARGE     PIC X(5).
           05  BORM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORM-STATUS-CODE           PIC X(3).
           05  BORM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORM-UPDATED-TS            PIC X(26).
           05  BORM-PORT-OF-LOADING       PIC X(5).
           05  BORM-COUNTRY-CODE          PIC X(2).
           05  BORM-CURRENCY-CODE         PIC X(3).
           05  BORM-EXPIRY-DATE           PIC 9(8).
           05  BORM-EXPIRY-DATE-R REDEFINES BORM-EXPIRY-DATE.
               10  BORM-YYYY  PIC 9(4).
               10  BORM-MM    PIC 99.
               10  BORM-DD    PIC 99.
           05  BORM-EFFECTIVE-DATE        PIC 9(8).
           05  BORM-EFFECTIVE-DATE-R REDEFINES BORM-EFFECTIVE-DATE.
               10  BORM-YYYY  PIC 9(4).
               10  BORM-MM    PIC 99.
               10  BORM-DD    PIC 99.
           05  BORM-SURVEYOR-REF          PIC X(12).
           05  BORM-FILLER          PIC X(37).
