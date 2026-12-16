      * ==================================================================
      * COPYBOOK : LEDB0721 - NORDIC1BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB0721.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(10).
           05  LEDB-VOYAGE-REF            PIC X(16).
           05  LEDB-PRIORITY              PIC S9(9) COMP.
           05  LEDB-APPROVED-FLAG         PIC X.
           05  LEDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDB-CURRENCY-CODE         PIC X(3).
           05  LEDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDB-EFFECTIVE-DATE        PIC 9(8).
           05  LEDB-EFFECTIVE-DATE-R REDEFINES LEDB-EFFECTIVE-DATE.
               10  LEDB-YYYY  PIC 9(4).
               10  LEDB-MM    PIC 99.
               10  LEDB-DD    PIC 99.
           05  LEDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDB-CREATED-BY            PIC X(12).
           05  LEDB-INSURED-NAME          PIC X(60).
           05  LEDB-EXPIRY-DATE           PIC 9(8).
           05  LEDB-EXPIRY-DATE-R REDEFINES LEDB-EXPIRY-DATE.
               10  LEDB-YYYY  PIC 9(4).
               10  LEDB-MM    PIC 99.
               10  LEDB-DD    PIC 99.
           05  LEDB-FILLER          PIC X(17).
