      * ==================================================================
      * COPYBOOK : INVP067F - AMER1PROJECT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVP067F.
           05  INVP-REC-TYPE        PIC X(2).
           05  INVP-INVOICE-NO            PIC X(12).
           05  INVP-PROJECT-REF           PIC X(10).
           05  INVP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVP-STATUS-CODE           PIC X(3).
           05  INVP-COUNTRY-CODE          PIC X(2).
           05  INVP-UPDATED-TS            PIC X(26).
           05  INVP-CURRENCY-CODE         PIC X(3).
           05  INVP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVP-PORT-OF-LOADING       PIC X(5).
           05  INVP-FILLER          PIC X(19).
