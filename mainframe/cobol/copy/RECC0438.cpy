      * ==================================================================
      * COPYBOOK : RECC0438 - BALTIC CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC0438.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(16).
           05  RECC-PORT-OF-DISCHARGE     PIC X(5).
           05  RECC-CURRENCY-CODE         PIC X(3).
           05  RECC-VOYAGE-REF            PIC X(16).
           05  RECC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECC-BROKER-REF            PIC X(14).
           05  RECC-CREATED-BY            PIC X(12).
           05  RECC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECC-FILLER          PIC X(36).
