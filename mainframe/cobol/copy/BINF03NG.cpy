      * ==================================================================
      * COPYBOOK : BINF03NG - GULF FLEET BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINF03NG.
           05  BINF-REC-TYPE        PIC X(2).
           05  BINF-BINDER-NO             PIC X(12).
           05  BINF-FLEET-REF             PIC X(10).
           05  BINF-REMARKS               PIC X(120).
           05  BINF-CURRENCY-CODE         PIC X(3).
           05  BINF-CREATED-TS            PIC X(26).
           05  BINF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINF-VOYAGE-REF            PIC X(16).
           05  BINF-INSURED-NAME          PIC X(60).
           05  BINF-VESSEL-NAME           PIC X(40).
           05  BINF-EFFECTIVE-DATE        PIC 9(8).
           05  BINF-EFFECTIVE-DATE-R REDEFINES BINF-EFFECTIVE-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-CREATED-BY            PIC X(12).
           05  BINF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINF-CANCELLED-FLAG        PIC X.
           05  BINF-STATUS-CODE           PIC X(3).
           05  BINF-FILLER          PIC X(20).
