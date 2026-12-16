      * ==================================================================
      * COPYBOOK : INVT03IR - GULF TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT03IR.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(10).
           05  INVT-REMARKS               PIC X(120).
           05  INVT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVT-INSURED-NAME          PIC X(60).
           05  INVT-UPDATED-TS            PIC X(26).
           05  INVT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVT-PERIL-CODE            PIC X(4).
           05  INVT-CURRENCY-CODE         PIC X(3).
           05  INVT-FILLER          PIC X(19).
