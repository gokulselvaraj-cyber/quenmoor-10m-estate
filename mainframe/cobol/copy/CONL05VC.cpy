      * ==================================================================
      * COPYBOOK : CONL05VC - APAC1LIABILITY CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL05VC.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONDITION-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(16).
           05  CONL-COUNTRY-CODE          PIC X(2).
           05  CONL-CARGO-CLASS           PIC X(4).
           05  CONL-TREATY-REF            PIC X(12).
           05  CONL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONL-APPROVED-FLAG         PIC X.
           05  CONL-SETTLEMENT-DATE       PIC 9(8).
           05  CONL-SETTLEMENT-DATE-R REDEFINES CONL-SETTLEMENT-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-PERIL-CODE            PIC X(4).
           05  CONL-FILLER          PIC X(16).
