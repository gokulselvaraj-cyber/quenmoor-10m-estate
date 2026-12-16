      * ==================================================================
      * COPYBOOK : POLM04JC - LEVANT MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM04JC.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(10).
           05  POLM-SURVEYOR-REF          PIC X(12).
           05  POLM-PERIL-CODE            PIC X(4).
           05  POLM-CREATED-TS            PIC X(26).
           05  POLM-BROKER-REF            PIC X(14).
           05  POLM-EFFECTIVE-DATE        PIC 9(8).
           05  POLM-EFFECTIVE-DATE-R REDEFINES POLM-EFFECTIVE-DATE.
               10  POLM-YYYY  PIC 9(4).
               10  POLM-MM    PIC 99.
               10  POLM-DD    PIC 99.
           05  POLM-INSURED-NAME          PIC X(60).
           05  POLM-COUNTRY-CODE          PIC X(2).
           05  POLM-CANCELLED-FLAG        PIC X.
           05  POLM-EXPIRY-DATE           PIC 9(8).
           05  POLM-EXPIRY-DATE-R REDEFINES POLM-EXPIRY-DATE.
               10  POLM-YYYY  PIC 9(4).
               10  POLM-MM    PIC 99.
               10  POLM-DD    PIC 99.
           05  POLM-QUANTITY              PIC S9(9) COMP.
           05  POLM-FILLER          PIC X(16).
