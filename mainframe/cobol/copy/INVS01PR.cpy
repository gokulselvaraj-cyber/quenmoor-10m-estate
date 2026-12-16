      * ==================================================================
      * COPYBOOK : INVS01PR - AMER STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS01PR.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(16).
           05  INVS-PERIL-CODE            PIC X(4).
           05  INVS-CARGO-CLASS           PIC X(4).
           05  INVS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVS-PORT-OF-DISCHARGE     PIC X(5).
           05  INVS-LINE-COUNT            PIC S9(9) COMP.
           05  INVS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVS-FILLER          PIC X(31).
