      * ==================================================================
      * COPYBOOK : INSM07QR - IBERIA1MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM07QR.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSM-SETTLEMENT-DATE       PIC 9(8).
           05  INSM-SETTLEMENT-DATE-R REDEFINES INSM-SETTLEMENT-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSM-UPDATED-TS            PIC X(26).
           05  INSM-QUANTITY              PIC S9(9) COMP.
           05  INSM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSM-PERIL-CODE            PIC X(4).
           05  INSM-EXPIRY-DATE           PIC 9(8).
           05  INSM-EXPIRY-DATE-R REDEFINES INSM-EXPIRY-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-STATUS-CODE           PIC X(3).
           05  INSM-COUNTRY-CODE          PIC X(2).
           05  INSM-CANCELLED-FLAG        PIC X.
           05  INSM-FILLER          PIC X(19).
