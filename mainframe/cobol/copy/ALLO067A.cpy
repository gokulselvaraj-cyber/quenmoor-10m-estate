      * ==================================================================
      * COPYBOOK : ALLO067A - AMER1OFFSHORE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLO067A.
           05  ALLO-REC-TYPE        PIC X(2).
           05  ALLO-ALLOCATION-NO         PIC X(12).
           05  ALLO-OFFSHORE-REF          PIC X(12).
           05  ALLO-EXPIRY-DATE           PIC 9(8).
           05  ALLO-EXPIRY-DATE-R REDEFINES ALLO-EXPIRY-DATE.
               10  ALLO-YYYY  PIC 9(4).
               10  ALLO-MM    PIC 99.
               10  ALLO-DD    PIC 99.
           05  ALLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLO-PRIORITY              PIC S9(9) COMP.
           05  ALLO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLO-SETTLEMENT-DATE       PIC 9(8).
           05  ALLO-SETTLEMENT-DATE-R REDEFINES ALLO-SETTLEMENT-DATE.
               10  ALLO-YYYY  PIC 9(4).
               10  ALLO-MM    PIC 99.
               10  ALLO-DD    PIC 99.
           05  ALLO-COUNTRY-CODE          PIC X(2).
           05  ALLO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLO-FILLER          PIC X(38).
