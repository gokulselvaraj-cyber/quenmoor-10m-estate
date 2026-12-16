      * ==================================================================
      * COPYBOOK : RESM0207 - AMER MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM0207.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(10).
           05  RESM-CANCELLED-FLAG        PIC X.
           05  RESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESM-BROKER-REF            PIC X(14).
           05  RESM-PORT-OF-LOADING       PIC X(5).
           05  RESM-CREATED-TS            PIC X(26).
           05  RESM-PORT-OF-DISCHARGE     PIC X(5).
           05  RESM-EXPIRY-DATE           PIC 9(8).
           05  RESM-EXPIRY-DATE-R REDEFINES RESM-EXPIRY-DATE.
               10  RESM-YYYY  PIC 9(4).
               10  RESM-MM    PIC 99.
               10  RESM-DD    PIC 99.
           05  RESM-PERIL-CODE            PIC X(4).
           05  RESM-COUNTRY-CODE          PIC X(2).
           05  RESM-SURVEYOR-REF          PIC X(12).
           05  RESM-FILLER          PIC X(23).
