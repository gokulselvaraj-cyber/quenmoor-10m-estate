      * ==================================================================
      * COPYBOOK : SLII0125 - EMEA INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII0125.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(16).
           05  SLII-SETTLEMENT-DATE       PIC 9(8).
           05  SLII-SETTLEMENT-DATE-R REDEFINES SLII-SETTLEMENT-DATE.
               10  SLII-YYYY  PIC 9(4).
               10  SLII-MM    PIC 99.
               10  SLII-DD    PIC 99.
           05  SLII-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLII-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLII-LIEN-FLAG             PIC X.
           05  SLII-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLII-EFFECTIVE-DATE        PIC 9(8).
           05  SLII-EFFECTIVE-DATE-R REDEFINES SLII-EFFECTIVE-DATE.
               10  SLII-YYYY  PIC 9(4).
               10  SLII-MM    PIC 99.
               10  SLII-DD    PIC 99.
           05  SLII-UPDATED-TS            PIC X(26).
           05  SLII-APPROVED-FLAG         PIC X.
           05  SLII-CARGO-CLASS           PIC X(4).
           05  SLII-PORT-OF-LOADING       PIC X(5).
           05  SLII-FILLER          PIC X(21).
