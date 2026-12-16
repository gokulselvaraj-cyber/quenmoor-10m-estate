      * ==================================================================
      * COPYBOOK : CONC001C - CARGO CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC001C.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONDITION-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONC-CREATED-TS            PIC X(26).
           05  CONC-CREATED-BY            PIC X(12).
           05  CONC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONC-VOYAGE-REF            PIC X(16).
           05  CONC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONC-EFFECTIVE-DATE        PIC 9(8).
           05  CONC-EFFECTIVE-DATE-R REDEFINES CONC-EFFECTIVE-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-VESSEL-NAME           PIC X(40).
           05  CONC-LIEN-FLAG             PIC X.
           05  CONC-EXPIRY-DATE           PIC 9(8).
           05  CONC-EXPIRY-DATE-R REDEFINES CONC-EXPIRY-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-QUANTITY              PIC S9(9) COMP.
           05  CONC-APPROVED-FLAG         PIC X.
           05  CONC-FILLER          PIC X(16).
