      * ==================================================================
      * COPYBOOK : ALLO00NA - EMEA OFFSHORE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLO00NA.
           05  ALLO-REC-TYPE        PIC X(2).
           05  ALLO-ALLOCATION-NO         PIC X(12).
           05  ALLO-OFFSHORE-REF          PIC X(16).
           05  ALLO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLO-EXPIRY-DATE           PIC 9(8).
           05  ALLO-EXPIRY-DATE-R REDEFINES ALLO-EXPIRY-DATE.
               10  ALLO-YYYY  PIC 9(4).
               10  ALLO-MM    PIC 99.
               10  ALLO-DD    PIC 99.
           05  ALLO-APPROVED-FLAG         PIC X.
           05  ALLO-COUNTRY-CODE          PIC X(2).
           05  ALLO-CANCELLED-FLAG        PIC X.
           05  ALLO-BROKER-REF            PIC X(14).
           05  ALLO-CREATED-BY            PIC X(12).
           05  ALLO-QUANTITY              PIC S9(9) COMP.
           05  ALLO-EFFECTIVE-DATE        PIC 9(8).
           05  ALLO-EFFECTIVE-DATE-R REDEFINES ALLO-EFFECTIVE-DATE.
               10  ALLO-YYYY  PIC 9(4).
               10  ALLO-MM    PIC 99.
               10  ALLO-DD    PIC 99.
           05  ALLO-FILLER          PIC X(38).
