      * ==================================================================
      * COPYBOOK : LEDP02ZD - IBERIA PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP02ZD.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(16).
           05  LEDP-BROKER-REF            PIC X(14).
           05  LEDP-REMARKS               PIC X(120).
           05  LEDP-PRIORITY              PIC S9(9) COMP.
           05  LEDP-QUANTITY              PIC S9(9) COMP.
           05  LEDP-CREATED-BY            PIC X(12).
           05  LEDP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDP-APPROVED-FLAG         PIC X.
           05  LEDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDP-LINE-COUNT            PIC S9(9) COMP.
           05  LEDP-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDP-FILLER          PIC X(17).
