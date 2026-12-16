      * ==================================================================
      * COPYBOOK : EXPH06BX - AMER1HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH06BX.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(10).
           05  EXPH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPH-COUNTRY-CODE          PIC X(2).
           05  EXPH-EFFECTIVE-DATE        PIC 9(8).
           05  EXPH-EFFECTIVE-DATE-R REDEFINES EXPH-EFFECTIVE-DATE.
               10  EXPH-YYYY  PIC 9(4).
               10  EXPH-MM    PIC 99.
               10  EXPH-DD    PIC 99.
           05  EXPH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPH-UPDATED-TS            PIC X(26).
           05  EXPH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPH-QUANTITY              PIC S9(9) COMP.
           05  EXPH-SETTLEMENT-DATE       PIC 9(8).
           05  EXPH-SETTLEMENT-DATE-R REDEFINES EXPH-SETTLEMENT-DATE.
               10  EXPH-YYYY  PIC 9(4).
               10  EXPH-MM    PIC 99.
               10  EXPH-DD    PIC 99.
           05  EXPH-VOYAGE-REF            PIC X(16).
           05  EXPH-TREATY-REF            PIC X(12).
           05  EXPH-CARGO-CLASS           PIC X(4).
           05  EXPH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPH-FILLER          PIC X(37).
