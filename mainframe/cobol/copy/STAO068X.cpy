      * ==================================================================
      * COPYBOOK : STAO068X - AMER1OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO068X.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(10).
           05  STAO-STATUS-CODE           PIC X(3).
           05  STAO-CARGO-CLASS           PIC X(4).
           05  STAO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAO-VESSEL-NAME           PIC X(40).
           05  STAO-REMARKS               PIC X(120).
           05  STAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAO-LINE-COUNT            PIC S9(9) COMP.
           05  STAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAO-APPROVED-FLAG         PIC X.
           05  STAO-INSURED-NAME          PIC X(60).
           05  STAO-SETTLEMENT-DATE       PIC 9(8).
           05  STAO-SETTLEMENT-DATE-R REDEFINES STAO-SETTLEMENT-DATE.
               10  STAO-YYYY  PIC 9(4).
               10  STAO-MM    PIC 99.
               10  STAO-DD    PIC 99.
           05  STAO-FILLER          PIC X(25).
