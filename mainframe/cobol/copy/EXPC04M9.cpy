      * ==================================================================
      * COPYBOOK : EXPC04M9 - LEVANT CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC04M9.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(10).
           05  EXPC-BROKER-REF            PIC X(14).
           05  EXPC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPC-PORT-OF-LOADING       PIC X(5).
           05  EXPC-EFFECTIVE-DATE        PIC 9(8).
           05  EXPC-EFFECTIVE-DATE-R REDEFINES EXPC-EFFECTIVE-DATE.
               10  EXPC-YYYY  PIC 9(4).
               10  EXPC-MM    PIC 99.
               10  EXPC-DD    PIC 99.
           05  EXPC-LIEN-FLAG             PIC X.
           05  EXPC-APPROVED-FLAG         PIC X.
           05  EXPC-PRIORITY              PIC S9(9) COMP.
           05  EXPC-COUNTRY-CODE          PIC X(2).
           05  EXPC-EXPIRY-DATE           PIC 9(8).
           05  EXPC-EXPIRY-DATE-R REDEFINES EXPC-EXPIRY-DATE.
               10  EXPC-YYYY  PIC 9(4).
               10  EXPC-MM    PIC 99.
               10  EXPC-DD    PIC 99.
           05  EXPC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPC-FILLER          PIC X(25).
