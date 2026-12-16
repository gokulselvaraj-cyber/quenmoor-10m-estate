      * ==================================================================
      * COPYBOOK : RATF06ES - AMER1FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF06ES.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(10).
           05  RATF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATF-PORT-OF-LOADING       PIC X(5).
           05  RATF-PRIORITY              PIC S9(9) COMP.
           05  RATF-CANCELLED-FLAG        PIC X.
           05  RATF-UPDATED-TS            PIC X(26).
           05  RATF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATF-VOYAGE-REF            PIC X(16).
           05  RATF-EFFECTIVE-DATE        PIC 9(8).
           05  RATF-EFFECTIVE-DATE-R REDEFINES RATF-EFFECTIVE-DATE.
               10  RATF-YYYY  PIC 9(4).
               10  RATF-MM    PIC 99.
               10  RATF-DD    PIC 99.
           05  RATF-CREATED-BY            PIC X(12).
           05  RATF-TREATY-REF            PIC X(12).
           05  RATF-FILLER          PIC X(20).
