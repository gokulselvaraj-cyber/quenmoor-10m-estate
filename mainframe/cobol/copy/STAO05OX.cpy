      * ==================================================================
      * COPYBOOK : STAO05OX - APAC1OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO05OX.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(12).
           05  STAO-PERIL-CODE            PIC X(4).
           05  STAO-SETTLEMENT-DATE       PIC 9(8).
           05  STAO-SETTLEMENT-DATE-R REDEFINES STAO-SETTLEMENT-DATE.
               10  STAO-YYYY  PIC 9(4).
               10  STAO-MM    PIC 99.
               10  STAO-DD    PIC 99.
           05  STAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAO-LINE-COUNT            PIC S9(9) COMP.
           05  STAO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAO-LIEN-FLAG             PIC X.
           05  STAO-REMARKS               PIC X(120).
           05  STAO-INSURED-NAME          PIC X(60).
           05  STAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAO-PRIORITY              PIC S9(9) COMP.
           05  STAO-FILLER          PIC X(25).
