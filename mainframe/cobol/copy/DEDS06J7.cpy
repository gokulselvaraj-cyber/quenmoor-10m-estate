      * ==================================================================
      * COPYBOOK : DEDS06J7 - AMER1STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS06J7.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(12).
           05  DEDS-EXPIRY-DATE           PIC 9(8).
           05  DEDS-EXPIRY-DATE-R REDEFINES DEDS-EXPIRY-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDS-SETTLEMENT-DATE       PIC 9(8).
           05  DEDS-SETTLEMENT-DATE-R REDEFINES DEDS-SETTLEMENT-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-INSURED-NAME          PIC X(60).
           05  DEDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDS-BROKER-REF            PIC X(14).
           05  DEDS-EFFECTIVE-DATE        PIC 9(8).
           05  DEDS-EFFECTIVE-DATE-R REDEFINES DEDS-EFFECTIVE-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-PRIORITY              PIC S9(9) COMP.
           05  DEDS-COUNTRY-CODE          PIC X(2).
           05  DEDS-FILLER          PIC X(35).
