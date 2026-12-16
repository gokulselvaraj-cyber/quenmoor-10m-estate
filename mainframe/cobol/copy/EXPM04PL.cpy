      * ==================================================================
      * COPYBOOK : EXPM04PL - LEVANT MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM04PL.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(10).
           05  EXPM-CREATED-TS            PIC X(26).
           05  EXPM-PERIL-CODE            PIC X(4).
           05  EXPM-STATUS-CODE           PIC X(3).
           05  EXPM-BROKER-REF            PIC X(14).
           05  EXPM-VOYAGE-REF            PIC X(16).
           05  EXPM-EFFECTIVE-DATE        PIC 9(8).
           05  EXPM-EFFECTIVE-DATE-R REDEFINES EXPM-EFFECTIVE-DATE.
               10  EXPM-YYYY  PIC 9(4).
               10  EXPM-MM    PIC 99.
               10  EXPM-DD    PIC 99.
           05  EXPM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPM-REMARKS               PIC X(120).
           05  EXPM-COUNTRY-CODE          PIC X(2).
           05  EXPM-UPDATED-TS            PIC X(26).
           05  EXPM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPM-FILLER          PIC X(25).
