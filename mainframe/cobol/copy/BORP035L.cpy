      * ==================================================================
      * COPYBOOK : BORP035L - IBERIA PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP035L.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(10).
           05  BORP-LIEN-FLAG             PIC X.
           05  BORP-LINE-COUNT            PIC S9(9) COMP.
           05  BORP-CANCELLED-FLAG        PIC X.
           05  BORP-SETTLEMENT-DATE       PIC 9(8).
           05  BORP-SETTLEMENT-DATE-R REDEFINES BORP-SETTLEMENT-DATE.
               10  BORP-YYYY  PIC 9(4).
               10  BORP-MM    PIC 99.
               10  BORP-DD    PIC 99.
           05  BORP-CARGO-CLASS           PIC X(4).
           05  BORP-INSURED-NAME          PIC X(60).
           05  BORP-EFFECTIVE-DATE        PIC 9(8).
           05  BORP-EFFECTIVE-DATE-R REDEFINES BORP-EFFECTIVE-DATE.
               10  BORP-YYYY  PIC 9(4).
               10  BORP-MM    PIC 99.
               10  BORP-DD    PIC 99.
           05  BORP-QUANTITY              PIC S9(9) COMP.
           05  BORP-REMARKS               PIC X(120).
           05  BORP-COUNTRY-CODE          PIC X(2).
           05  BORP-FILLER          PIC X(25).
