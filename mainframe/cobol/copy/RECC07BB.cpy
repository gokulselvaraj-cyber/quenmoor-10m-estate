      * ==================================================================
      * COPYBOOK : RECC07BB - IBERIA1CARGO RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC07BB.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECONCILIATION-NO     PIC X(12).
           05  RECC-CARGO-REF             PIC X(12).
           05  RECC-LIEN-FLAG             PIC X.
           05  RECC-REMARKS               PIC X(120).
           05  RECC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECC-PERIL-CODE            PIC X(4).
           05  RECC-EFFECTIVE-DATE        PIC 9(8).
           05  RECC-EFFECTIVE-DATE-R REDEFINES RECC-EFFECTIVE-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-INSURED-NAME          PIC X(60).
           05  RECC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECC-STATUS-CODE           PIC X(3).
           05  RECC-TREATY-REF            PIC X(12).
           05  RECC-FILLER          PIC X(39).
