      * ==================================================================
      * COPYBOOK : BINF05BG - EMEA1FLEET BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINF05BG.
           05  BINF-REC-TYPE        PIC X(2).
           05  BINF-BINDER-NO             PIC X(12).
           05  BINF-FLEET-REF             PIC X(16).
           05  BINF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINF-TREATY-REF            PIC X(12).
           05  BINF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINF-EFFECTIVE-DATE        PIC 9(8).
           05  BINF-EFFECTIVE-DATE-R REDEFINES BINF-EFFECTIVE-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-VESSEL-NAME           PIC X(40).
           05  BINF-CARGO-CLASS           PIC X(4).
           05  BINF-CANCELLED-FLAG        PIC X.
           05  BINF-REMARKS               PIC X(120).
           05  BINF-FILLER          PIC X(20).
