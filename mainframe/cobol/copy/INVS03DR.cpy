      * ==================================================================
      * COPYBOOK : INVS03DR - GULF STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS03DR.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(10).
           05  INVS-QUANTITY              PIC S9(9) COMP.
           05  INVS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVS-REMARKS               PIC X(120).
           05  INVS-COUNTRY-CODE          PIC X(2).
           05  INVS-VESSEL-NAME           PIC X(40).
           05  INVS-CONTACT-EMAIL         PIC X(80).
           05  INVS-PRIORITY              PIC S9(9) COMP.
           05  INVS-FILLER          PIC X(31).
