      * ==================================================================
      * COPYBOOK : LEDH02SP - IBERIA HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH02SP.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(12).
           05  LEDH-VESSEL-NAME           PIC X(40).
           05  LEDH-PORT-OF-LOADING       PIC X(5).
           05  LEDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDH-QUANTITY              PIC S9(9) COMP.
           05  LEDH-LINE-COUNT            PIC S9(9) COMP.
           05  LEDH-CANCELLED-FLAG        PIC X.
           05  LEDH-REMARKS               PIC X(120).
           05  LEDH-LIEN-FLAG             PIC X.
           05  LEDH-VOYAGE-REF            PIC X(16).
           05  LEDH-CARGO-CLASS           PIC X(4).
           05  LEDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDH-FILLER          PIC X(17).
