      * ==================================================================
      * COPYBOOK : ALLS03NM - GULF STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS03NM.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(12).
           05  ALLS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLS-BROKER-REF            PIC X(14).
           05  ALLS-SURVEYOR-REF          PIC X(12).
           05  ALLS-COUNTRY-CODE          PIC X(2).
           05  ALLS-EXPIRY-DATE           PIC 9(8).
           05  ALLS-EXPIRY-DATE-R REDEFINES ALLS-EXPIRY-DATE.
               10  ALLS-YYYY  PIC 9(4).
               10  ALLS-MM    PIC 99.
               10  ALLS-DD    PIC 99.
           05  ALLS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLS-EFFECTIVE-DATE        PIC 9(8).
           05  ALLS-EFFECTIVE-DATE-R REDEFINES ALLS-EFFECTIVE-DATE.
               10  ALLS-YYYY  PIC 9(4).
               10  ALLS-MM    PIC 99.
               10  ALLS-DD    PIC 99.
           05  ALLS-FILLER          PIC X(26).
