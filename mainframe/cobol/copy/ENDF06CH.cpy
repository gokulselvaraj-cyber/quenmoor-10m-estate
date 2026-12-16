      * ==================================================================
      * COPYBOOK : ENDF06CH - AMER1FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF06CH.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(10).
           05  ENDF-STATUS-CODE           PIC X(3).
           05  ENDF-INSURED-NAME          PIC X(60).
           05  ENDF-SETTLEMENT-DATE       PIC 9(8).
           05  ENDF-SETTLEMENT-DATE-R REDEFINES ENDF-SETTLEMENT-DATE.
               10  ENDF-YYYY  PIC 9(4).
               10  ENDF-MM    PIC 99.
               10  ENDF-DD    PIC 99.
           05  ENDF-VOYAGE-REF            PIC X(16).
           05  ENDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDF-CARGO-CLASS           PIC X(4).
           05  ENDF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDF-EFFECTIVE-DATE        PIC 9(8).
           05  ENDF-EFFECTIVE-DATE-R REDEFINES ENDF-EFFECTIVE-DATE.
               10  ENDF-YYYY  PIC 9(4).
               10  ENDF-MM    PIC 99.
               10  ENDF-DD    PIC 99.
           05  ENDF-FILLER          PIC X(33).
