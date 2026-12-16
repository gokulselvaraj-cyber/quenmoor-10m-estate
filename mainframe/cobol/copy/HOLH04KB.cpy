      * ==================================================================
      * COPYBOOK : HOLH04KB - LEVANT HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH04KB.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(16).
           05  HOLH-EXPIRY-DATE           PIC 9(8).
           05  HOLH-EXPIRY-DATE-R REDEFINES HOLH-EXPIRY-DATE.
               10  HOLH-YYYY  PIC 9(4).
               10  HOLH-MM    PIC 99.
               10  HOLH-DD    PIC 99.
           05  HOLH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLH-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLH-QUANTITY              PIC S9(9) COMP.
           05  HOLH-COUNTRY-CODE          PIC X(2).
           05  HOLH-SURVEYOR-REF          PIC X(12).
           05  HOLH-PERIL-CODE            PIC X(4).
           05  HOLH-CREATED-BY            PIC X(12).
           05  HOLH-FILLER          PIC X(27).
