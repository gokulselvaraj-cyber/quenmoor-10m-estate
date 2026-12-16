      * ==================================================================
      * COPYBOOK : LEDH000P - HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH000P.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(10).
           05  LEDH-REMARKS               PIC X(120).
           05  LEDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDH-PORT-OF-LOADING       PIC X(5).
           05  LEDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDH-CANCELLED-FLAG        PIC X.
           05  LEDH-LINE-COUNT            PIC S9(9) COMP.
           05  LEDH-PRIORITY              PIC S9(9) COMP.
           05  LEDH-VOYAGE-REF            PIC X(16).
           05  LEDH-FILLER          PIC X(17).
