      * ==================================================================
      * COPYBOOK : SURO06G4 - AMER1OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO06G4.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(10).
           05  SURO-EFFECTIVE-DATE        PIC 9(8).
           05  SURO-EFFECTIVE-DATE-R REDEFINES SURO-EFFECTIVE-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-UPDATED-TS            PIC X(26).
           05  SURO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURO-CARGO-CLASS           PIC X(4).
           05  SURO-APPROVED-FLAG         PIC X.
           05  SURO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURO-LIEN-FLAG             PIC X.
           05  SURO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURO-FILLER          PIC X(20).
