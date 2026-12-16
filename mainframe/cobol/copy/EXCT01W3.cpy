      * ==================================================================
      * COPYBOOK : EXCT01W3 - AMER TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT01W3.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(12).
           05  EXCT-REMARKS               PIC X(120).
           05  EXCT-CREATED-TS            PIC X(26).
           05  EXCT-EFFECTIVE-DATE        PIC 9(8).
           05  EXCT-EFFECTIVE-DATE-R REDEFINES EXCT-EFFECTIVE-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCT-CANCELLED-FLAG        PIC X.
           05  EXCT-INSURED-NAME          PIC X(60).
           05  EXCT-PORT-OF-LOADING       PIC X(5).
           05  EXCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCT-CREATED-BY            PIC X(12).
           05  EXCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCT-FILLER          PIC X(19).
