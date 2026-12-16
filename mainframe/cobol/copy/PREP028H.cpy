      * ==================================================================
      * COPYBOOK : PREP028H - NORDIC PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP028H.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(16).
           05  PREP-VOYAGE-REF            PIC X(16).
           05  PREP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREP-EXPIRY-DATE           PIC 9(8).
           05  PREP-EXPIRY-DATE-R REDEFINES PREP-EXPIRY-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-REMARKS               PIC X(120).
           05  PREP-EFFECTIVE-DATE        PIC 9(8).
           05  PREP-EFFECTIVE-DATE-R REDEFINES PREP-EFFECTIVE-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREP-CREATED-TS            PIC X(26).
           05  PREP-UPDATED-TS            PIC X(26).
           05  PREP-INSURED-NAME          PIC X(60).
           05  PREP-SETTLEMENT-DATE       PIC 9(8).
           05  PREP-SETTLEMENT-DATE-R REDEFINES PREP-SETTLEMENT-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-CANCELLED-FLAG        PIC X.
           05  PREP-CREATED-BY            PIC X(12).
           05  PREP-FILLER          PIC X(33).
