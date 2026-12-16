      * ==================================================================
      * COPYBOOK : INVS015R - APAC STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS015R.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(10).
           05  INVS-APPROVED-FLAG         PIC X.
           05  INVS-STATUS-CODE           PIC X(3).
           05  INVS-CARGO-CLASS           PIC X(4).
           05  INVS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVS-CREATED-BY            PIC X(12).
           05  INVS-CONTACT-EMAIL         PIC X(80).
           05  INVS-UPDATED-TS            PIC X(26).
           05  INVS-FILLER          PIC X(31).
