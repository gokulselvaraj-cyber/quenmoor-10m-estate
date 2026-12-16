      * ==================================================================
      * COPYBOOK : INVS001R - STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS001R.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(16).
           05  INVS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVS-LINE-COUNT            PIC S9(9) COMP.
           05  INVS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVS-SURVEYOR-REF          PIC X(12).
           05  INVS-INSURED-NAME          PIC X(60).
           05  INVS-REMARKS               PIC X(120).
           05  INVS-CREATED-BY            PIC X(12).
           05  INVS-FILLER          PIC X(31).
