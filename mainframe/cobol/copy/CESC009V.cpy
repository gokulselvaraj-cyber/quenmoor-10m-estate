      * ==================================================================
      * COPYBOOK : CESC009V - CARGO CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESC009V.
           05  CESC-REC-TYPE        PIC X(2).
           05  CESC-CESSION-NO            PIC X(12).
           05  CESC-CARGO-REF             PIC X(12).
           05  CESC-PRIORITY              PIC S9(9) COMP.
           05  CESC-COUNTRY-CODE          PIC X(2).
           05  CESC-TREATY-REF            PIC X(12).
           05  CESC-QUANTITY              PIC S9(9) COMP.
           05  CESC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESC-REMARKS               PIC X(120).
           05  CESC-EFFECTIVE-DATE        PIC 9(8).
           05  CESC-EFFECTIVE-DATE-R REDEFINES CESC-EFFECTIVE-DATE.
               10  CESC-YYYY  PIC 9(4).
               10  CESC-MM    PIC 99.
               10  CESC-DD    PIC 99.
           05  CESC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESC-FILLER          PIC X(35).
