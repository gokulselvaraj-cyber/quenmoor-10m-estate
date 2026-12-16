      * ==================================================================
      * COPYBOOK : SALS00W9 - EMEA STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS00W9.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(16).
           05  SALS-UPDATED-TS            PIC X(26).
           05  SALS-TREATY-REF            PIC X(12).
           05  SALS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALS-CREATED-TS            PIC X(26).
           05  SALS-QUANTITY              PIC S9(9) COMP.
           05  SALS-INSURED-NAME          PIC X(60).
           05  SALS-FILLER          PIC X(25).
