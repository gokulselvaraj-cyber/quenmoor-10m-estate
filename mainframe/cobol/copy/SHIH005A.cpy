      * ==================================================================
      * COPYBOOK : SHIH005A - HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH005A.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(12).
           05  SHIH-EFFECTIVE-DATE        PIC 9(8).
           05  SHIH-EFFECTIVE-DATE-R REDEFINES SHIH-EFFECTIVE-DATE.
               10  SHIH-YYYY  PIC 9(4).
               10  SHIH-MM    PIC 99.
               10  SHIH-DD    PIC 99.
           05  SHIH-PERIL-CODE            PIC X(4).
           05  SHIH-CARGO-CLASS           PIC X(4).
           05  SHIH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIH-EXPIRY-DATE           PIC 9(8).
           05  SHIH-EXPIRY-DATE-R REDEFINES SHIH-EXPIRY-DATE.
               10  SHIH-YYYY  PIC 9(4).
               10  SHIH-MM    PIC 99.
               10  SHIH-DD    PIC 99.
           05  SHIH-CURRENCY-CODE         PIC X(3).
           05  SHIH-CREATED-BY            PIC X(12).
           05  SHIH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIH-FILLER          PIC X(38).
