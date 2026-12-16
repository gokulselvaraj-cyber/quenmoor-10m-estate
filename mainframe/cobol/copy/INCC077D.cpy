      * ==================================================================
      * COPYBOOK : INCC077D - NORDIC1CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC077D.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(10).
           05  INCC-CREATED-BY            PIC X(12).
           05  INCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCC-EFFECTIVE-DATE        PIC 9(8).
           05  INCC-EFFECTIVE-DATE-R REDEFINES INCC-EFFECTIVE-DATE.
               10  INCC-YYYY  PIC 9(4).
               10  INCC-MM    PIC 99.
               10  INCC-DD    PIC 99.
           05  INCC-CANCELLED-FLAG        PIC X.
           05  INCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCC-EXPIRY-DATE           PIC 9(8).
           05  INCC-EXPIRY-DATE-R REDEFINES INCC-EXPIRY-DATE.
               10  INCC-YYYY  PIC 9(4).
               10  INCC-MM    PIC 99.
               10  INCC-DD    PIC 99.
           05  INCC-PORT-OF-LOADING       PIC X(5).
           05  INCC-LIEN-FLAG             PIC X.
           05  INCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCC-VESSEL-NAME           PIC X(40).
           05  INCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCC-COUNTRY-CODE          PIC X(2).
           05  INCC-FILLER          PIC X(17).
