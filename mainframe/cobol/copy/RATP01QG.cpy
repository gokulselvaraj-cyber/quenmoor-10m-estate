      * ==================================================================
      * COPYBOOK : RATP01QG - AMER PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP01QG.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(12).
           05  RATP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATP-CREATED-BY            PIC X(12).
           05  RATP-INSURED-NAME          PIC X(60).
           05  RATP-PORT-OF-LOADING       PIC X(5).
           05  RATP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATP-CARGO-CLASS           PIC X(4).
           05  RATP-CURRENCY-CODE         PIC X(3).
           05  RATP-CONTACT-EMAIL         PIC X(80).
           05  RATP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATP-EXPIRY-DATE           PIC 9(8).
           05  RATP-EXPIRY-DATE-R REDEFINES RATP-EXPIRY-DATE.
               10  RATP-YYYY  PIC 9(4).
               10  RATP-MM    PIC 99.
               10  RATP-DD    PIC 99.
           05  RATP-FILLER          PIC X(32).
