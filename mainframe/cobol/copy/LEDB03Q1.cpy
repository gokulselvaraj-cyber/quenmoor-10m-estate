      * ==================================================================
      * COPYBOOK : LEDB03Q1 - GULF BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB03Q1.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(16).
           05  LEDB-PORT-OF-LOADING       PIC X(5).
           05  LEDB-CARGO-CLASS           PIC X(4).
           05  LEDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDB-QUANTITY              PIC S9(9) COMP.
           05  LEDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDB-LIEN-FLAG             PIC X.
           05  LEDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDB-FILLER          PIC X(17).
