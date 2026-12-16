      * ==================================================================
      * COPYBOOK : CLAO06D6 - AMER1OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO06D6.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(16).
           05  CLAO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAO-INSURED-NAME          PIC X(60).
           05  CLAO-PORT-OF-LOADING       PIC X(5).
           05  CLAO-CONTACT-EMAIL         PIC X(80).
           05  CLAO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-QUANTITY              PIC S9(9) COMP.
           05  CLAO-CARGO-CLASS           PIC X(4).
           05  CLAO-UPDATED-TS            PIC X(26).
           05  CLAO-EXPIRY-DATE           PIC 9(8).
           05  CLAO-EXPIRY-DATE-R REDEFINES CLAO-EXPIRY-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-FILLER          PIC X(34).
