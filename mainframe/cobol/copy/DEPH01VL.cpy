      * ==================================================================
      * COPYBOOK : DEPH01VL - AMER HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH01VL.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(10).
           05  DEPH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPH-CANCELLED-FLAG        PIC X.
           05  DEPH-LIEN-FLAG             PIC X.
           05  DEPH-CARGO-CLASS           PIC X(4).
           05  DEPH-LINE-COUNT            PIC S9(9) COMP.
           05  DEPH-PORT-OF-LOADING       PIC X(5).
           05  DEPH-VOYAGE-REF            PIC X(16).
           05  DEPH-QUANTITY              PIC S9(9) COMP.
           05  DEPH-EFFECTIVE-DATE        PIC 9(8).
           05  DEPH-EFFECTIVE-DATE-R REDEFINES DEPH-EFFECTIVE-DATE.
               10  DEPH-YYYY  PIC 9(4).
               10  DEPH-MM    PIC 99.
               10  DEPH-DD    PIC 99.
           05  DEPH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPH-PERIL-CODE            PIC X(4).
           05  DEPH-FILLER          PIC X(25).
