      * ==================================================================
      * COPYBOOK : COVP03UI - GULF PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP03UI.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(16).
           05  COVP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVP-UPDATED-TS            PIC X(26).
           05  COVP-LIEN-FLAG             PIC X.
           05  COVP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVP-EXPIRY-DATE           PIC 9(8).
           05  COVP-EXPIRY-DATE-R REDEFINES COVP-EXPIRY-DATE.
               10  COVP-YYYY  PIC 9(4).
               10  COVP-MM    PIC 99.
               10  COVP-DD    PIC 99.
           05  COVP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVP-CREATED-TS            PIC X(26).
           05  COVP-CONTACT-EMAIL         PIC X(80).
           05  COVP-FILLER          PIC X(34).
