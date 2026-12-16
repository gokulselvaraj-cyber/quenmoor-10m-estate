      * ==================================================================
      * COPYBOOK : RESO01B7 - APAC OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO01B7.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(10).
           05  RESO-COUNTRY-CODE          PIC X(2).
           05  RESO-CREATED-BY            PIC X(12).
           05  RESO-PORT-OF-DISCHARGE     PIC X(5).
           05  RESO-EXPIRY-DATE           PIC 9(8).
           05  RESO-EXPIRY-DATE-R REDEFINES RESO-EXPIRY-DATE.
               10  RESO-YYYY  PIC 9(4).
               10  RESO-MM    PIC 99.
               10  RESO-DD    PIC 99.
           05  RESO-REMARKS               PIC X(120).
           05  RESO-APPROVED-FLAG         PIC X.
           05  RESO-INSURED-NAME          PIC X(60).
           05  RESO-LINE-COUNT            PIC S9(9) COMP.
           05  RESO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESO-EFFECTIVE-DATE        PIC 9(8).
           05  RESO-EFFECTIVE-DATE-R REDEFINES RESO-EFFECTIVE-DATE.
               10  RESO-YYYY  PIC 9(4).
               10  RESO-MM    PIC 99.
               10  RESO-DD    PIC 99.
           05  RESO-SURVEYOR-REF          PIC X(12).
           05  RESO-FILLER          PIC X(35).
