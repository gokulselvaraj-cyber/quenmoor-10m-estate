      * ==================================================================
      * COPYBOOK : EXCF06H3 - AMER1FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF06H3.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-PORT-OF-LOADING       PIC X(5).
           05  EXCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCF-EXPIRY-DATE           PIC 9(8).
           05  EXCF-EXPIRY-DATE-R REDEFINES EXCF-EXPIRY-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCF-COUNTRY-CODE          PIC X(2).
           05  EXCF-EFFECTIVE-DATE        PIC 9(8).
           05  EXCF-EFFECTIVE-DATE-R REDEFINES EXCF-EFFECTIVE-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-TREATY-REF            PIC X(12).
           05  EXCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCF-CREATED-BY            PIC X(12).
           05  EXCF-UPDATED-TS            PIC X(26).
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-FILLER          PIC X(31).
