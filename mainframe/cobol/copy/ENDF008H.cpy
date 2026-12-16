      * ==================================================================
      * COPYBOOK : ENDF008H - FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF008H.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(10).
           05  ENDF-SURVEYOR-REF          PIC X(12).
           05  ENDF-CARGO-CLASS           PIC X(4).
           05  ENDF-PRIORITY              PIC S9(9) COMP.
           05  ENDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDF-COUNTRY-CODE          PIC X(2).
           05  ENDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDF-UPDATED-TS            PIC X(26).
           05  ENDF-VOYAGE-REF            PIC X(16).
           05  ENDF-EFFECTIVE-DATE        PIC 9(8).
           05  ENDF-EFFECTIVE-DATE-R REDEFINES ENDF-EFFECTIVE-DATE.
               10  ENDF-YYYY  PIC 9(4).
               10  ENDF-MM    PIC 99.
               10  ENDF-DD    PIC 99.
           05  ENDF-SETTLEMENT-DATE       PIC 9(8).
           05  ENDF-SETTLEMENT-DATE-R REDEFINES ENDF-SETTLEMENT-DATE.
               10  ENDF-YYYY  PIC 9(4).
               10  ENDF-MM    PIC 99.
               10  ENDF-DD    PIC 99.
           05  ENDF-LIEN-FLAG             PIC X.
           05  ENDF-STATUS-CODE           PIC X(3).
           05  ENDF-FILLER          PIC X(33).
