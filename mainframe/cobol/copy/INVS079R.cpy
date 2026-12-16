      * ==================================================================
      * COPYBOOK : INVS079R - IBERIA1STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS079R.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(16).
           05  INVS-PRIORITY              PIC S9(9) COMP.
           05  INVS-CREATED-BY            PIC X(12).
           05  INVS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVS-CREATED-TS            PIC X(26).
           05  INVS-QUANTITY              PIC S9(9) COMP.
           05  INVS-REMARKS               PIC X(120).
           05  INVS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVS-LINE-COUNT            PIC S9(9) COMP.
           05  INVS-PERIL-CODE            PIC X(4).
           05  INVS-BROKER-REF            PIC X(14).
           05  INVS-STATUS-CODE           PIC X(3).
           05  INVS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVS-FILLER          PIC X(31).
