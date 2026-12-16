      * ==================================================================
      * COPYBOOK : EXCS01R3 - AMER STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS01R3.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(10).
           05  EXCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCS-REMARKS               PIC X(120).
           05  EXCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCS-LINE-COUNT            PIC S9(9) COMP.
           05  EXCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCS-EXPIRY-DATE           PIC 9(8).
           05  EXCS-EXPIRY-DATE-R REDEFINES EXCS-EXPIRY-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-FILLER          PIC X(31).
