      * ==================================================================
      * COPYBOOK : COMO06CU - AMER1OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO06CU.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(16).
           05  COMO-COUNTRY-CODE          PIC X(2).
           05  COMO-EXPIRY-DATE           PIC 9(8).
           05  COMO-EXPIRY-DATE-R REDEFINES COMO-EXPIRY-DATE.
               10  COMO-YYYY  PIC 9(4).
               10  COMO-MM    PIC 99.
               10  COMO-DD    PIC 99.
           05  COMO-LIEN-FLAG             PIC X.
           05  COMO-CREATED-BY            PIC X(12).
           05  COMO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMO-VESSEL-NAME           PIC X(40).
           05  COMO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMO-EFFECTIVE-DATE        PIC 9(8).
           05  COMO-EFFECTIVE-DATE-R REDEFINES COMO-EFFECTIVE-DATE.
               10  COMO-YYYY  PIC 9(4).
               10  COMO-MM    PIC 99.
               10  COMO-DD    PIC 99.
           05  COMO-TREATY-REF            PIC X(12).
           05  COMO-FILLER          PIC X(22).
