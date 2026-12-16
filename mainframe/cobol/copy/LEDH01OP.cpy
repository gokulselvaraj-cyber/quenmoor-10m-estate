      * ==================================================================
      * COPYBOOK : LEDH01OP - AMER HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH01OP.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(12).
           05  LEDH-PORT-OF-LOADING       PIC X(5).
           05  LEDH-CANCELLED-FLAG        PIC X.
           05  LEDH-VOYAGE-REF            PIC X(16).
           05  LEDH-REMARKS               PIC X(120).
           05  LEDH-LIEN-FLAG             PIC X.
           05  LEDH-CARGO-CLASS           PIC X(4).
           05  LEDH-UPDATED-TS            PIC X(26).
           05  LEDH-FILLER          PIC X(17).
