      * ==================================================================
      * COPYBOOK : STAS07L9 - IBERIA1STORAGE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAS07L9.
           05  STAS-REC-TYPE        PIC X(2).
           05  STAS-STATEMENT-NO          PIC X(12).
           05  STAS-STORAGE-REF           PIC X(10).
           05  STAS-LINE-COUNT            PIC S9(9) COMP.
           05  STAS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAS-CREATED-BY            PIC X(12).
           05  STAS-REMARKS               PIC X(120).
           05  STAS-SURVEYOR-REF          PIC X(12).
           05  STAS-CARGO-CLASS           PIC X(4).
           05  STAS-INSURED-NAME          PIC X(60).
           05  STAS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAS-CURRENCY-CODE         PIC X(3).
           05  STAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAS-BROKER-REF            PIC X(14).
           05  STAS-CREATED-TS            PIC X(26).
           05  STAS-FILLER          PIC X(37).
