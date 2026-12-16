      * ==================================================================
      * COPYBOOK : INVT05QR - APAC1TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT05QR.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(12).
           05  INVT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVT-LINE-COUNT            PIC S9(9) COMP.
           05  INVT-INSURED-NAME          PIC X(60).
           05  INVT-PORT-OF-DISCHARGE     PIC X(5).
           05  INVT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVT-EXPIRY-DATE           PIC 9(8).
           05  INVT-EXPIRY-DATE-R REDEFINES INVT-EXPIRY-DATE.
               10  INVT-YYYY  PIC 9(4).
               10  INVT-MM    PIC 99.
               10  INVT-DD    PIC 99.
           05  INVT-CARGO-CLASS           PIC X(4).
           05  INVT-REMARKS               PIC X(120).
           05  INVT-PERIL-CODE            PIC X(4).
           05  INVT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVT-FILLER          PIC X(19).
