      * ==================================================================
      * COPYBOOK : SALS00C9 - STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS00C9.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(16).
           05  SALS-CARGO-CLASS           PIC X(4).
           05  SALS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALS-CURRENCY-CODE         PIC X(3).
           05  SALS-SURVEYOR-REF          PIC X(12).
           05  SALS-UPDATED-TS            PIC X(26).
           05  SALS-CONTACT-EMAIL         PIC X(80).
           05  SALS-EFFECTIVE-DATE        PIC 9(8).
           05  SALS-EFFECTIVE-DATE-R REDEFINES SALS-EFFECTIVE-DATE.
               10  SALS-YYYY  PIC 9(4).
               10  SALS-MM    PIC 99.
               10  SALS-DD    PIC 99.
           05  SALS-FILLER          PIC X(25).
