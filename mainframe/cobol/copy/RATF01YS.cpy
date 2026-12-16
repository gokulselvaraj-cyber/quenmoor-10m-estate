      * ==================================================================
      * COPYBOOK : RATF01YS - AMER FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF01YS.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(10).
           05  RATF-LIEN-FLAG             PIC X.
           05  RATF-CANCELLED-FLAG        PIC X.
           05  RATF-STATUS-CODE           PIC X(3).
           05  RATF-UPDATED-TS            PIC X(26).
           05  RATF-VOYAGE-REF            PIC X(16).
           05  RATF-LINE-COUNT            PIC S9(9) COMP.
           05  RATF-CARGO-CLASS           PIC X(4).
           05  RATF-COUNTRY-CODE          PIC X(2).
           05  RATF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATF-FILLER          PIC X(20).
