      * ==================================================================
      * COPYBOOK : CESC01XV - AMER CARGO CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESC01XV.
           05  CESC-REC-TYPE        PIC X(2).
           05  CESC-CESSION-NO            PIC X(12).
           05  CESC-CARGO-REF             PIC X(16).
           05  CESC-CREATED-BY            PIC X(12).
           05  CESC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESC-VESSEL-NAME           PIC X(40).
           05  CESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESC-REMARKS               PIC X(120).
           05  CESC-VOYAGE-REF            PIC X(16).
           05  CESC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESC-FILLER          PIC X(35).
