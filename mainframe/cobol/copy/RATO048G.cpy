      * ==================================================================
      * COPYBOOK : RATO048G - BALTIC OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO048G.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(16).
           05  RATO-STATUS-CODE           PIC X(3).
           05  RATO-REMARKS               PIC X(120).
           05  RATO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATO-SETTLEMENT-DATE       PIC 9(8).
           05  RATO-SETTLEMENT-DATE-R REDEFINES RATO-SETTLEMENT-DATE.
               10  RATO-YYYY  PIC 9(4).
               10  RATO-MM    PIC 99.
               10  RATO-DD    PIC 99.
           05  RATO-UPDATED-TS            PIC X(26).
           05  RATO-EXPIRY-DATE           PIC 9(8).
           05  RATO-EXPIRY-DATE-R REDEFINES RATO-EXPIRY-DATE.
               10  RATO-YYYY  PIC 9(4).
               10  RATO-MM    PIC 99.
               10  RATO-DD    PIC 99.
           05  RATO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATO-FILLER          PIC X(32).
