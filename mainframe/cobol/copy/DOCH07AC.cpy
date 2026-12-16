      * ==================================================================
      * COPYBOOK : DOCH07AC - IBERIA1HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH07AC.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(16).
           05  DOCH-CURRENCY-CODE         PIC X(3).
           05  DOCH-INSURED-NAME          PIC X(60).
           05  DOCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCH-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCH-CREATED-BY            PIC X(12).
           05  DOCH-VOYAGE-REF            PIC X(16).
           05  DOCH-LINE-COUNT            PIC S9(9) COMP.
           05  DOCH-PORT-OF-LOADING       PIC X(5).
           05  DOCH-FILLER          PIC X(28).
