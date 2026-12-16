      * ==================================================================
      * COPYBOOK : LEDB0361 - IBERIA BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB0361.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(12).
           05  LEDB-VOYAGE-REF            PIC X(16).
           05  LEDB-CANCELLED-FLAG        PIC X.
           05  LEDB-CARGO-CLASS           PIC X(4).
           05  LEDB-CONTACT-EMAIL         PIC X(80).
           05  LEDB-PERIL-CODE            PIC X(4).
           05  LEDB-UPDATED-TS            PIC X(26).
           05  LEDB-REMARKS               PIC X(120).
           05  LEDB-VESSEL-NAME           PIC X(40).
           05  LEDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDB-FILLER          PIC X(17).
