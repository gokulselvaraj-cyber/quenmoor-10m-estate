      * ==================================================================
      * COPYBOOK : LEDH06OP - NORDIC1HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH06OP.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(10).
           05  LEDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDH-VOYAGE-REF            PIC X(16).
           05  LEDH-CURRENCY-CODE         PIC X(3).
           05  LEDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDH-CONTACT-EMAIL         PIC X(80).
           05  LEDH-PRIORITY              PIC S9(9) COMP.
           05  LEDH-QUANTITY              PIC S9(9) COMP.
           05  LEDH-EXPIRY-DATE           PIC 9(8).
           05  LEDH-EXPIRY-DATE-R REDEFINES LEDH-EXPIRY-DATE.
               10  LEDH-YYYY  PIC 9(4).
               10  LEDH-MM    PIC 99.
               10  LEDH-DD    PIC 99.
           05  LEDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDH-FILLER          PIC X(17).
