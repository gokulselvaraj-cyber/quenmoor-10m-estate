      * ==================================================================
      * COPYBOOK : CLAO01KP - APAC OFFSHORE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO01KP.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAIM-NO              PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(10).
           05  CLAO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAO-TREATY-REF            PIC X(12).
           05  CLAO-COUNTRY-CODE          PIC X(2).
           05  CLAO-REMARKS               PIC X(120).
           05  CLAO-CARGO-CLASS           PIC X(4).
           05  CLAO-EFFECTIVE-DATE        PIC 9(8).
           05  CLAO-EFFECTIVE-DATE-R REDEFINES CLAO-EFFECTIVE-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-UPDATED-TS            PIC X(26).
           05  CLAO-FILLER          PIC X(17).
