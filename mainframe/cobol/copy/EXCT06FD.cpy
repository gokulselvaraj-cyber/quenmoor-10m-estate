      * ==================================================================
      * COPYBOOK : EXCT06FD - AMER1TRANSIT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT06FD.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCLUSION-NO          PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(16).
           05  EXCT-PORT-OF-LOADING       PIC X(5).
           05  EXCT-EXPIRY-DATE           PIC 9(8).
           05  EXCT-EXPIRY-DATE-R REDEFINES EXCT-EXPIRY-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-CURRENCY-CODE         PIC X(3).
           05  EXCT-QUANTITY              PIC S9(9) COMP.
           05  EXCT-CANCELLED-FLAG        PIC X.
           05  EXCT-CREATED-TS            PIC X(26).
           05  EXCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCT-FILLER          PIC X(17).
