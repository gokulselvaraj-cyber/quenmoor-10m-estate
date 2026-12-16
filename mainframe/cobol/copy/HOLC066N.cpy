      * ==================================================================
      * COPYBOOK : HOLC066N - AMER1CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC066N.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(12).
           05  HOLC-INSURED-NAME          PIC X(60).
           05  HOLC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLC-STATUS-CODE           PIC X(3).
           05  HOLC-REMARKS               PIC X(120).
           05  HOLC-EFFECTIVE-DATE        PIC 9(8).
           05  HOLC-EFFECTIVE-DATE-R REDEFINES HOLC-EFFECTIVE-DATE.
               10  HOLC-YYYY  PIC 9(4).
               10  HOLC-MM    PIC 99.
               10  HOLC-DD    PIC 99.
           05  HOLC-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLC-CREATED-TS            PIC X(26).
           05  HOLC-PORT-OF-LOADING       PIC X(5).
           05  HOLC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLC-FILLER          PIC X(39).
