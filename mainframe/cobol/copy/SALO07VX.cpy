      * ==================================================================
      * COPYBOOK : SALO07VX - GULF1OFFSHORE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALO07VX.
           05  SALO-REC-TYPE        PIC X(2).
           05  SALO-SALVAGE-NO            PIC X(12).
           05  SALO-OFFSHORE-REF          PIC X(12).
           05  SALO-PERIL-CODE            PIC X(4).
           05  SALO-LIEN-FLAG             PIC X.
           05  SALO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALO-CARGO-CLASS           PIC X(4).
           05  SALO-CONTACT-EMAIL         PIC X(80).
           05  SALO-QUANTITY              PIC S9(9) COMP.
           05  SALO-PORT-OF-LOADING       PIC X(5).
           05  SALO-EXPIRY-DATE           PIC 9(8).
           05  SALO-EXPIRY-DATE-R REDEFINES SALO-EXPIRY-DATE.
               10  SALO-YYYY  PIC 9(4).
               10  SALO-MM    PIC 99.
               10  SALO-DD    PIC 99.
           05  SALO-SETTLEMENT-DATE       PIC 9(8).
           05  SALO-SETTLEMENT-DATE-R REDEFINES SALO-SETTLEMENT-DATE.
               10  SALO-YYYY  PIC 9(4).
               10  SALO-MM    PIC 99.
               10  SALO-DD    PIC 99.
           05  SALO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALO-CREATED-BY            PIC X(12).
           05  SALO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALO-FILLER          PIC X(37).
