      * ==================================================================
      * COPYBOOK : RATM06LG - AMER1MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM06LG.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(16).
           05  RATM-EFFECTIVE-DATE        PIC 9(8).
           05  RATM-EFFECTIVE-DATE-R REDEFINES RATM-EFFECTIVE-DATE.
               10  RATM-YYYY  PIC 9(4).
               10  RATM-MM    PIC 99.
               10  RATM-DD    PIC 99.
           05  RATM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATM-APPROVED-FLAG         PIC X.
           05  RATM-CARGO-CLASS           PIC X(4).
           05  RATM-CANCELLED-FLAG        PIC X.
           05  RATM-LIEN-FLAG             PIC X.
           05  RATM-UPDATED-TS            PIC X(26).
           05  RATM-CURRENCY-CODE         PIC X(3).
           05  RATM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATM-PERIL-CODE            PIC X(4).
           05  RATM-QUANTITY              PIC S9(9) COMP.
           05  RATM-FILLER          PIC X(20).
