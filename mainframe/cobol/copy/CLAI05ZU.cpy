      * ==================================================================
      * COPYBOOK : CLAI05ZU - APAC1INLAND CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI05ZU.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAUSE-NO             PIC X(12).
           05  CLAI-INLAND-REF            PIC X(16).
           05  CLAI-SURVEYOR-REF          PIC X(12).
           05  CLAI-TREATY-REF            PIC X(12).
           05  CLAI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAI-INSURED-NAME          PIC X(60).
           05  CLAI-PRIORITY              PIC S9(9) COMP.
           05  CLAI-EFFECTIVE-DATE        PIC 9(8).
           05  CLAI-EFFECTIVE-DATE-R REDEFINES CLAI-EFFECTIVE-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-EXPIRY-DATE           PIC 9(8).
           05  CLAI-EXPIRY-DATE-R REDEFINES CLAI-EXPIRY-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-CURRENCY-CODE         PIC X(3).
           05  CLAI-COUNTRY-CODE          PIC X(2).
           05  CLAI-SETTLEMENT-DATE       PIC 9(8).
           05  CLAI-SETTLEMENT-DATE-R REDEFINES CLAI-SETTLEMENT-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-FILLER          PIC X(34).
