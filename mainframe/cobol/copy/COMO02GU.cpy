      * ==================================================================
      * COPYBOOK : COMO02GU - NORDIC OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO02GU.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(10).
           05  COMO-EFFECTIVE-DATE        PIC 9(8).
           05  COMO-EFFECTIVE-DATE-R REDEFINES COMO-EFFECTIVE-DATE.
               10  COMO-YYYY  PIC 9(4).
               10  COMO-MM    PIC 99.
               10  COMO-DD    PIC 99.
           05  COMO-LINE-COUNT            PIC S9(9) COMP.
           05  COMO-CARGO-CLASS           PIC X(4).
           05  COMO-CANCELLED-FLAG        PIC X.
           05  COMO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMO-PRIORITY              PIC S9(9) COMP.
           05  COMO-INSURED-NAME          PIC X(60).
           05  COMO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMO-FILLER          PIC X(22).
