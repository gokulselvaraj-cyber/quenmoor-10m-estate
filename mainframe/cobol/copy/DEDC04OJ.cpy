      * ==================================================================
      * COPYBOOK : DEDC04OJ - LEVANT CARGO DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDC04OJ.
           05  DEDC-REC-TYPE        PIC X(2).
           05  DEDC-DEDUCTIBLE-NO         PIC X(12).
           05  DEDC-CARGO-REF             PIC X(12).
           05  DEDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDC-APPROVED-FLAG         PIC X.
           05  DEDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDC-SURVEYOR-REF          PIC X(12).
           05  DEDC-CARGO-CLASS           PIC X(4).
           05  DEDC-LINE-COUNT            PIC S9(9) COMP.
           05  DEDC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDC-LIEN-FLAG             PIC X.
           05  DEDC-PERIL-CODE            PIC X(4).
           05  DEDC-FILLER          PIC X(35).
