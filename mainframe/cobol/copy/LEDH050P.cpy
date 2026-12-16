      * ==================================================================
      * COPYBOOK : LEDH050P - EMEA1HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH050P.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(10).
           05  LEDH-SETTLEMENT-DATE       PIC 9(8).
           05  LEDH-SETTLEMENT-DATE-R REDEFINES LEDH-SETTLEMENT-DATE.
               10  LEDH-YYYY  PIC 9(4).
               10  LEDH-MM    PIC 99.
               10  LEDH-DD    PIC 99.
           05  LEDH-LINE-COUNT            PIC S9(9) COMP.
           05  LEDH-PORT-OF-LOADING       PIC X(5).
           05  LEDH-UPDATED-TS            PIC X(26).
           05  LEDH-CREATED-TS            PIC X(26).
           05  LEDH-VOYAGE-REF            PIC X(16).
           05  LEDH-CONTACT-EMAIL         PIC X(80).
           05  LEDH-FILLER          PIC X(17).
