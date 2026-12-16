      * ==================================================================
      * COPYBOOK : LIMH01NQ - APAC HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH01NQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(12).
           05  LIMH-EFFECTIVE-DATE        PIC 9(8).
           05  LIMH-EFFECTIVE-DATE-R REDEFINES LIMH-EFFECTIVE-DATE.
               10  LIMH-YYYY  PIC 9(4).
               10  LIMH-MM    PIC 99.
               10  LIMH-DD    PIC 99.
           05  LIMH-CREATED-TS            PIC X(26).
           05  LIMH-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMH-UPDATED-TS            PIC X(26).
           05  LIMH-SURVEYOR-REF          PIC X(12).
           05  LIMH-VESSEL-NAME           PIC X(40).
           05  LIMH-INSURED-NAME          PIC X(60).
           05  LIMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMH-CARGO-CLASS           PIC X(4).
           05  LIMH-FILLER          PIC X(30).
