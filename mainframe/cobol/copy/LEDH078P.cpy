      * ==================================================================
      * COPYBOOK : LEDH078P - IBERIA1HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH078P.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(16).
           05  LEDH-CANCELLED-FLAG        PIC X.
           05  LEDH-CONTACT-EMAIL         PIC X(80).
           05  LEDH-CREATED-BY            PIC X(12).
           05  LEDH-PERIL-CODE            PIC X(4).
           05  LEDH-VOYAGE-REF            PIC X(16).
           05  LEDH-APPROVED-FLAG         PIC X.
           05  LEDH-UPDATED-TS            PIC X(26).
           05  LEDH-LINE-COUNT            PIC S9(9) COMP.
           05  LEDH-FILLER          PIC X(17).
