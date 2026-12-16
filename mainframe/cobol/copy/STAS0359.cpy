      * ==================================================================
      * COPYBOOK : STAS0359 - IBERIA STORAGE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAS0359.
           05  STAS-REC-TYPE        PIC X(2).
           05  STAS-STATEMENT-NO          PIC X(12).
           05  STAS-STORAGE-REF           PIC X(12).
           05  STAS-PORT-OF-DISCHARGE     PIC X(5).
           05  STAS-SETTLEMENT-DATE       PIC 9(8).
           05  STAS-SETTLEMENT-DATE-R REDEFINES STAS-SETTLEMENT-DATE.
               10  STAS-YYYY  PIC 9(4).
               10  STAS-MM    PIC 99.
               10  STAS-DD    PIC 99.
           05  STAS-UPDATED-TS            PIC X(26).
           05  STAS-LIEN-FLAG             PIC X.
           05  STAS-PORT-OF-LOADING       PIC X(5).
           05  STAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAS-CARGO-CLASS           PIC X(4).
           05  STAS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAS-EXPIRY-DATE           PIC 9(8).
           05  STAS-EXPIRY-DATE-R REDEFINES STAS-EXPIRY-DATE.
               10  STAS-YYYY  PIC 9(4).
               10  STAS-MM    PIC 99.
               10  STAS-DD    PIC 99.
           05  STAS-LINE-COUNT            PIC S9(9) COMP.
           05  STAS-FILLER          PIC X(37).
