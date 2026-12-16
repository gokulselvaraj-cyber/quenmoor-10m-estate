      * ==================================================================
      * COPYBOOK : LEDB0861 - GULF1BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB0861.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(16).
           05  LEDB-TREATY-REF            PIC X(12).
           05  LEDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDB-COUNTRY-CODE          PIC X(2).
           05  LEDB-UPDATED-TS            PIC X(26).
           05  LEDB-REMARKS               PIC X(120).
           05  LEDB-LIEN-FLAG             PIC X.
           05  LEDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDB-CANCELLED-FLAG        PIC X.
           05  LEDB-CREATED-BY            PIC X(12).
           05  LEDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDB-FILLER          PIC X(17).
