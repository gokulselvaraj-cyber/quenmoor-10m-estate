      * ==================================================================
      * COPYBOOK : JOUO01JQ - APAC OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO01JQ.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(16).
           05  JOUO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUO-VESSEL-NAME           PIC X(40).
           05  JOUO-LIEN-FLAG             PIC X.
           05  JOUO-INSURED-NAME          PIC X(60).
           05  JOUO-EFFECTIVE-DATE        PIC 9(8).
           05  JOUO-EFFECTIVE-DATE-R REDEFINES JOUO-EFFECTIVE-DATE.
               10  JOUO-YYYY  PIC 9(4).
               10  JOUO-MM    PIC 99.
               10  JOUO-DD    PIC 99.
           05  JOUO-COUNTRY-CODE          PIC X(2).
           05  JOUO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUO-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUO-UPDATED-TS            PIC X(26).
           05  JOUO-REMARKS               PIC X(120).
           05  JOUO-PORT-OF-LOADING       PIC X(5).
           05  JOUO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUO-FILLER          PIC X(30).
