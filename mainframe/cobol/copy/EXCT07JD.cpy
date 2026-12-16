      * ==================================================================
      * COPYBOOK : EXCT07JD - IBERIA1TRANSIT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT07JD.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCLUSION-NO          PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(12).
           05  EXCT-CANCELLED-FLAG        PIC X.
           05  EXCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCT-CREATED-BY            PIC X(12).
           05  EXCT-QUANTITY              PIC S9(9) COMP.
           05  EXCT-VESSEL-NAME           PIC X(40).
           05  EXCT-CARGO-CLASS           PIC X(4).
           05  EXCT-PORT-OF-LOADING       PIC X(5).
           05  EXCT-EFFECTIVE-DATE        PIC 9(8).
           05  EXCT-EFFECTIVE-DATE-R REDEFINES EXCT-EFFECTIVE-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-PERIL-CODE            PIC X(4).
           05  EXCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCT-FILLER          PIC X(17).
