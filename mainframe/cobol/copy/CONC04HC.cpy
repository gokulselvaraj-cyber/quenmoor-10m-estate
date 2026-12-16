      * ==================================================================
      * COPYBOOK : CONC04HC - LEVANT CARGO CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC04HC.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONDITION-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONC-LIEN-FLAG             PIC X.
           05  CONC-CREATED-BY            PIC X(12).
           05  CONC-INSURED-NAME          PIC X(60).
           05  CONC-COUNTRY-CODE          PIC X(2).
           05  CONC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONC-VOYAGE-REF            PIC X(16).
           05  CONC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONC-APPROVED-FLAG         PIC X.
           05  CONC-FILLER          PIC X(16).
