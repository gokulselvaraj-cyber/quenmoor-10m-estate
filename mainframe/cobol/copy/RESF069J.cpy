      * ==================================================================
      * COPYBOOK : RESF069J - AMER1FLEET RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESF069J.
           05  RESF-REC-TYPE        PIC X(2).
           05  RESF-RESERVE-NO            PIC X(12).
           05  RESF-FLEET-REF             PIC X(10).
           05  RESF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESF-EXPIRY-DATE           PIC 9(8).
           05  RESF-EXPIRY-DATE-R REDEFINES RESF-EXPIRY-DATE.
               10  RESF-YYYY  PIC 9(4).
               10  RESF-MM    PIC 99.
               10  RESF-DD    PIC 99.
           05  RESF-PORT-OF-LOADING       PIC X(5).
           05  RESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESF-SETTLEMENT-DATE       PIC 9(8).
           05  RESF-SETTLEMENT-DATE-R REDEFINES RESF-SETTLEMENT-DATE.
               10  RESF-YYYY  PIC 9(4).
               10  RESF-MM    PIC 99.
               10  RESF-DD    PIC 99.
           05  RESF-CARGO-CLASS           PIC X(4).
           05  RESF-LIEN-FLAG             PIC X.
           05  RESF-UPDATED-TS            PIC X(26).
           05  RESF-COUNTRY-CODE          PIC X(2).
           05  RESF-PORT-OF-DISCHARGE     PIC X(5).
           05  RESF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESF-FILLER          PIC X(23).
