      * ==================================================================
      * COPYBOOK : CLAO01X6 - AMER OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO01X6.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(10).
           05  CLAO-PORT-OF-LOADING       PIC X(5).
           05  CLAO-QUANTITY              PIC S9(9) COMP.
           05  CLAO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAO-LIEN-FLAG             PIC X.
           05  CLAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAO-SETTLEMENT-DATE       PIC 9(8).
           05  CLAO-SETTLEMENT-DATE-R REDEFINES CLAO-SETTLEMENT-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-APPROVED-FLAG         PIC X.
           05  CLAO-CANCELLED-FLAG        PIC X.
           05  CLAO-CREATED-BY            PIC X(12).
           05  CLAO-INSURED-NAME          PIC X(60).
           05  CLAO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAO-FILLER          PIC X(34).
