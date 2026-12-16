      * ==================================================================
      * COPYBOOK : QUOT00SE - EMEA TRANSIT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOT00SE.
           05  QUOT-REC-TYPE        PIC X(2).
           05  QUOT-QUOTE-NO              PIC X(12).
           05  QUOT-TRANSIT-REF           PIC X(10).
           05  QUOT-VOYAGE-REF            PIC X(16).
           05  QUOT-CARGO-CLASS           PIC X(4).
           05  QUOT-COUNTRY-CODE          PIC X(2).
           05  QUOT-PERIL-CODE            PIC X(4).
           05  QUOT-QUANTITY              PIC S9(9) COMP.
           05  QUOT-PRIORITY              PIC S9(9) COMP.
           05  QUOT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOT-EXPIRY-DATE           PIC 9(8).
           05  QUOT-EXPIRY-DATE-R REDEFINES QUOT-EXPIRY-DATE.
               10  QUOT-YYYY  PIC 9(4).
               10  QUOT-MM    PIC 99.
               10  QUOT-DD    PIC 99.
           05  QUOT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOT-FILLER          PIC X(30).
