      * ==================================================================
      * COPYBOOK : CLAO0096 - OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO0096.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(10).
           05  CLAO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-LIEN-FLAG             PIC X.
           05  CLAO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAO-QUANTITY              PIC S9(9) COMP.
           05  CLAO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAO-SURVEYOR-REF          PIC X(12).
           05  CLAO-FILLER          PIC X(34).
