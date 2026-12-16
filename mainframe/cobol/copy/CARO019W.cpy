      * ==================================================================
      * COPYBOOK : CARO019W - APAC OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO019W.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(16).
           05  CARO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARO-CURRENCY-CODE         PIC X(3).
           05  CARO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARO-COUNTRY-CODE          PIC X(2).
           05  CARO-QUANTITY              PIC S9(9) COMP.
           05  CARO-BROKER-REF            PIC X(14).
           05  CARO-PERIL-CODE            PIC X(4).
           05  CARO-CARGO-CLASS           PIC X(4).
           05  CARO-STATUS-CODE           PIC X(3).
           05  CARO-PORT-OF-LOADING       PIC X(5).
           05  CARO-SETTLEMENT-DATE       PIC 9(8).
           05  CARO-SETTLEMENT-DATE-R REDEFINES CARO-SETTLEMENT-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-FILLER          PIC X(36).
