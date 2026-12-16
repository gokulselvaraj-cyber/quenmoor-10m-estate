      * ==================================================================
      * COPYBOOK : INVS051R - EMEA1STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS051R.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(16).
           05  INVS-UPDATED-TS            PIC X(26).
           05  INVS-CREATED-BY            PIC X(12).
           05  INVS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVS-QUANTITY              PIC S9(9) COMP.
           05  INVS-EXPIRY-DATE           PIC 9(8).
           05  INVS-EXPIRY-DATE-R REDEFINES INVS-EXPIRY-DATE.
               10  INVS-YYYY  PIC 9(4).
               10  INVS-MM    PIC 99.
               10  INVS-DD    PIC 99.
           05  INVS-TREATY-REF            PIC X(12).
           05  INVS-COUNTRY-CODE          PIC X(2).
           05  INVS-FILLER          PIC X(31).
