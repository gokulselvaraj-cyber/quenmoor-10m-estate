      * ==================================================================
      * COPYBOOK : RATR02ZG - IBERIA REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR02ZG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(12).
           05  RATR-CREATED-BY            PIC X(12).
           05  RATR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATR-CARGO-CLASS           PIC X(4).
           05  RATR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATR-LIEN-FLAG             PIC X.
           05  RATR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATR-FILLER          PIC X(20).
