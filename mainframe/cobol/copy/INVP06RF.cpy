      * ==================================================================
      * COPYBOOK : INVP06RF - NORDIC1PROJECT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVP06RF.
           05  INVP-REC-TYPE        PIC X(2).
           05  INVP-INVOICE-NO            PIC X(12).
           05  INVP-PROJECT-REF           PIC X(12).
           05  INVP-REMARKS               PIC X(120).
           05  INVP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVP-UPDATED-TS            PIC X(26).
           05  INVP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVP-BROKER-REF            PIC X(14).
           05  INVP-COUNTRY-CODE          PIC X(2).
           05  INVP-APPROVED-FLAG         PIC X.
           05  INVP-FILLER          PIC X(19).
