      * ==================================================================
      * COPYBOOK : INVT02ER - NORDIC TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT02ER.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(12).
           05  INVT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVT-CREATED-TS            PIC X(26).
           05  INVT-PORT-OF-LOADING       PIC X(5).
           05  INVT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVT-PORT-OF-DISCHARGE     PIC X(5).
           05  INVT-PERIL-CODE            PIC X(4).
           05  INVT-FILLER          PIC X(19).
