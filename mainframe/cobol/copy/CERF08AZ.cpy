      * ==================================================================
      * COPYBOOK : CERF08AZ - GULF1FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF08AZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(12).
           05  CERF-VOYAGE-REF            PIC X(16).
           05  CERF-COUNTRY-CODE          PIC X(2).
           05  CERF-CREATED-TS            PIC X(26).
           05  CERF-EXPIRY-DATE           PIC 9(8).
           05  CERF-EXPIRY-DATE-R REDEFINES CERF-EXPIRY-DATE.
               10  CERF-YYYY  PIC 9(4).
               10  CERF-MM    PIC 99.
               10  CERF-DD    PIC 99.
           05  CERF-LIEN-FLAG             PIC X.
           05  CERF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERF-CREATED-BY            PIC X(12).
           05  CERF-FILLER          PIC X(27).
