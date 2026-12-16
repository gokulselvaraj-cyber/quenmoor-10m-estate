      * ==================================================================
      * COPYBOOK : LEDB0221 - AMER BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB0221.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(12).
           05  LEDB-CREATED-TS            PIC X(26).
           05  LEDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDB-VOYAGE-REF            PIC X(16).
           05  LEDB-PERIL-CODE            PIC X(4).
           05  LEDB-CONTACT-EMAIL         PIC X(80).
           05  LEDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDB-APPROVED-FLAG         PIC X.
           05  LEDB-CURRENCY-CODE         PIC X(3).
           05  LEDB-FILLER          PIC X(17).
