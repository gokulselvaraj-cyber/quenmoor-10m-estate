      * ==================================================================
      * COPYBOOK : LEDB04U1 - LEVANT BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB04U1.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(10).
           05  LEDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDB-CREATED-TS            PIC X(26).
           05  LEDB-CURRENCY-CODE         PIC X(3).
           05  LEDB-LIEN-FLAG             PIC X.
           05  LEDB-CONTACT-EMAIL         PIC X(80).
           05  LEDB-QUANTITY              PIC S9(9) COMP.
           05  LEDB-INSURED-NAME          PIC X(60).
           05  LEDB-FILLER          PIC X(17).
