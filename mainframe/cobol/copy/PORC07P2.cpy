      * ==================================================================
      * COPYBOOK : PORC07P2 - IBERIA1CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC07P2.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(16).
           05  PORC-VOYAGE-REF            PIC X(16).
           05  PORC-CANCELLED-FLAG        PIC X.
           05  PORC-BROKER-REF            PIC X(14).
           05  PORC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORC-COUNTRY-CODE          PIC X(2).
           05  PORC-CREATED-TS            PIC X(26).
           05  PORC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORC-INSURED-NAME          PIC X(60).
           05  PORC-VESSEL-NAME           PIC X(40).
           05  PORC-SURVEYOR-REF          PIC X(12).
           05  PORC-APPROVED-FLAG         PIC X.
           05  PORC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORC-FILLER          PIC X(30).
