      * ==================================================================
      * COPYBOOK : SALS05C9 - EMEA1STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS05C9.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(10).
           05  SALS-REMARKS               PIC X(120).
           05  SALS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALS-COUNTRY-CODE          PIC X(2).
           05  SALS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALS-PERIL-CODE            PIC X(4).
           05  SALS-CURRENCY-CODE         PIC X(3).
           05  SALS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALS-EFFECTIVE-DATE        PIC 9(8).
           05  SALS-EFFECTIVE-DATE-R REDEFINES SALS-EFFECTIVE-DATE.
               10  SALS-YYYY  PIC 9(4).
               10  SALS-MM    PIC 99.
               10  SALS-DD    PIC 99.
           05  SALS-QUANTITY              PIC S9(9) COMP.
           05  SALS-FILLER          PIC X(25).
