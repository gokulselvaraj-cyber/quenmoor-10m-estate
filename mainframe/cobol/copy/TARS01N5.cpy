      * ==================================================================
      * COPYBOOK : TARS01N5 - APAC STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS01N5.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(10).
           05  TARS-COUNTRY-CODE          PIC X(2).
           05  TARS-CANCELLED-FLAG        PIC X.
           05  TARS-VOYAGE-REF            PIC X(16).
           05  TARS-STATUS-CODE           PIC X(3).
           05  TARS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARS-CREATED-TS            PIC X(26).
           05  TARS-BROKER-REF            PIC X(14).
           05  TARS-FILLER          PIC X(33).
