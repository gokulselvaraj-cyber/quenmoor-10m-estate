      * ==================================================================
      * COPYBOOK : TARR04LT - LEVANT REINSURANCE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARR04LT.
           05  TARR-REC-TYPE        PIC X(2).
           05  TARR-TARIFF-NO             PIC X(12).
           05  TARR-REINSURANCE-REF       PIC X(12).
           05  TARR-CREATED-TS            PIC X(26).
           05  TARR-APPROVED-FLAG         PIC X.
           05  TARR-SURVEYOR-REF          PIC X(12).
           05  TARR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARR-EFFECTIVE-DATE        PIC 9(8).
           05  TARR-EFFECTIVE-DATE-R REDEFINES TARR-EFFECTIVE-DATE.
               10  TARR-YYYY  PIC 9(4).
               10  TARR-MM    PIC 99.
               10  TARR-DD    PIC 99.
           05  TARR-UPDATED-TS            PIC X(26).
           05  TARR-FILLER          PIC X(33).
