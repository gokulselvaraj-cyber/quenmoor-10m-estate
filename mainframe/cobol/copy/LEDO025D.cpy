      * ==================================================================
      * COPYBOOK : LEDO025D - AMER OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO025D.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(16).
           05  LEDO-CREATED-BY            PIC X(12).
           05  LEDO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDO-PERIL-CODE            PIC X(4).
           05  LEDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDO-APPROVED-FLAG         PIC X.
           05  LEDO-PORT-OF-LOADING       PIC X(5).
           05  LEDO-FILLER          PIC X(17).
