      * ==================================================================
      * COPYBOOK : INVT04MR - LEVANT TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT04MR.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(10).
           05  INVT-SETTLEMENT-DATE       PIC 9(8).
           05  INVT-SETTLEMENT-DATE-R REDEFINES INVT-SETTLEMENT-DATE.
               10  INVT-YYYY  PIC 9(4).
               10  INVT-MM    PIC 99.
               10  INVT-DD    PIC 99.
           05  INVT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVT-BROKER-REF            PIC X(14).
           05  INVT-CANCELLED-FLAG        PIC X.
           05  INVT-VOYAGE-REF            PIC X(16).
           05  INVT-CURRENCY-CODE         PIC X(3).
           05  INVT-PRIORITY              PIC S9(9) COMP.
           05  INVT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVT-EXPIRY-DATE           PIC 9(8).
           05  INVT-EXPIRY-DATE-R REDEFINES INVT-EXPIRY-DATE.
               10  INVT-YYYY  PIC 9(4).
               10  INVT-MM    PIC 99.
               10  INVT-DD    PIC 99.
           05  INVT-UPDATED-TS            PIC X(26).
           05  INVT-FILLER          PIC X(19).
