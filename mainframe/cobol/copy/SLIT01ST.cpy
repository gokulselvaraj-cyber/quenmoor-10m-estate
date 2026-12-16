      * ==================================================================
      * COPYBOOK : SLIT01ST - AMER TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT01ST.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(12).
           05  SLIT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIT-EFFECTIVE-DATE        PIC 9(8).
           05  SLIT-EFFECTIVE-DATE-R REDEFINES SLIT-EFFECTIVE-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-CONTACT-EMAIL         PIC X(80).
           05  SLIT-UPDATED-TS            PIC X(26).
           05  SLIT-SETTLEMENT-DATE       PIC 9(8).
           05  SLIT-SETTLEMENT-DATE-R REDEFINES SLIT-SETTLEMENT-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-REMARKS               PIC X(120).
           05  SLIT-COUNTRY-CODE          PIC X(2).
           05  SLIT-FILLER          PIC X(21).
