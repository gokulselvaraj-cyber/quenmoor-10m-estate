      * ==================================================================
      * COPYBOOK : INVT01AR - APAC TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT01AR.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(16).
           05  INVT-PERIL-CODE            PIC X(4).
           05  INVT-INSURED-NAME          PIC X(60).
           05  INVT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVT-CURRENCY-CODE         PIC X(3).
           05  INVT-PRIORITY              PIC S9(9) COMP.
           05  INVT-LIEN-FLAG             PIC X.
           05  INVT-FILLER          PIC X(19).
