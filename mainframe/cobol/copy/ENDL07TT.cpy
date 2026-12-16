      * ==================================================================
      * COPYBOOK : ENDL07TT - GULF1LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL07TT.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(10).
           05  ENDL-CARGO-CLASS           PIC X(4).
           05  ENDL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDL-CURRENCY-CODE         PIC X(3).
           05  ENDL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDL-LIEN-FLAG             PIC X.
           05  ENDL-VESSEL-NAME           PIC X(40).
           05  ENDL-SETTLEMENT-DATE       PIC 9(8).
           05  ENDL-SETTLEMENT-DATE-R REDEFINES ENDL-SETTLEMENT-DATE.
               10  ENDL-YYYY  PIC 9(4).
               10  ENDL-MM    PIC 99.
               10  ENDL-DD    PIC 99.
           05  ENDL-STATUS-CODE           PIC X(3).
           05  ENDL-FILLER          PIC X(33).
