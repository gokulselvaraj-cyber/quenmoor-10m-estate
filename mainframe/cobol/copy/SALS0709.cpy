      * ==================================================================
      * COPYBOOK : SALS0709 - NORDIC1STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS0709.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(10).
           05  SALS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALS-REMARKS               PIC X(120).
           05  SALS-PERIL-CODE            PIC X(4).
           05  SALS-CARGO-CLASS           PIC X(4).
           05  SALS-SETTLEMENT-DATE       PIC 9(8).
           05  SALS-SETTLEMENT-DATE-R REDEFINES SALS-SETTLEMENT-DATE.
               10  SALS-YYYY  PIC 9(4).
               10  SALS-MM    PIC 99.
               10  SALS-DD    PIC 99.
           05  SALS-EFFECTIVE-DATE        PIC 9(8).
           05  SALS-EFFECTIVE-DATE-R REDEFINES SALS-EFFECTIVE-DATE.
               10  SALS-YYYY  PIC 9(4).
               10  SALS-MM    PIC 99.
               10  SALS-DD    PIC 99.
           05  SALS-LINE-COUNT            PIC S9(9) COMP.
           05  SALS-FILLER          PIC X(25).
