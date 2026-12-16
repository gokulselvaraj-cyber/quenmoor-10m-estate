      * ==================================================================
      * COPYBOOK : RATF02IS - NORDIC FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF02IS.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(10).
           05  RATF-CREATED-TS            PIC X(26).
           05  RATF-PERIL-CODE            PIC X(4).
           05  RATF-QUANTITY              PIC S9(9) COMP.
           05  RATF-VOYAGE-REF            PIC X(16).
           05  RATF-CREATED-BY            PIC X(12).
           05  RATF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATF-LINE-COUNT            PIC S9(9) COMP.
           05  RATF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATF-COUNTRY-CODE          PIC X(2).
           05  RATF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATF-FILLER          PIC X(20).
