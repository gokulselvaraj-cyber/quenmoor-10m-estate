      * ==================================================================
      * COPYBOOK : LEDO06LD - AMER1OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO06LD.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(16).
           05  LEDO-COUNTRY-CODE          PIC X(2).
           05  LEDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDO-PERIL-CODE            PIC X(4).
           05  LEDO-CARGO-CLASS           PIC X(4).
           05  LEDO-CREATED-BY            PIC X(12).
           05  LEDO-LIEN-FLAG             PIC X.
           05  LEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDO-LINE-COUNT            PIC S9(9) COMP.
           05  LEDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDO-FILLER          PIC X(17).
