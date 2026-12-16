      * ==================================================================
      * COPYBOOK : CONC068A - AMER1CARGO CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC068A.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONTAINER-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(12).
           05  CONC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONC-QUANTITY              PIC S9(9) COMP.
           05  CONC-TREATY-REF            PIC X(12).
           05  CONC-LIEN-FLAG             PIC X.
           05  CONC-VOYAGE-REF            PIC X(16).
           05  CONC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONC-LINE-COUNT            PIC S9(9) COMP.
           05  CONC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONC-APPROVED-FLAG         PIC X.
           05  CONC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONC-CARGO-CLASS           PIC X(4).
           05  CONC-COUNTRY-CODE          PIC X(2).
           05  CONC-FILLER          PIC X(26).
