      * ==================================================================
      * COPYBOOK : SURO00C4 - OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO00C4.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(16).
           05  SURO-LINE-COUNT            PIC S9(9) COMP.
           05  SURO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURO-PORT-OF-DISCHARGE     PIC X(5).
           05  SURO-CREATED-BY            PIC X(12).
           05  SURO-INSURED-NAME          PIC X(60).
           05  SURO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURO-TREATY-REF            PIC X(12).
           05  SURO-CARGO-CLASS           PIC X(4).
           05  SURO-LIEN-FLAG             PIC X.
           05  SURO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURO-EXPIRY-DATE           PIC 9(8).
           05  SURO-EXPIRY-DATE-R REDEFINES SURO-EXPIRY-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-FILLER          PIC X(20).
