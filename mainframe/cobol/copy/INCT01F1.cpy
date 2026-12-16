      * ==================================================================
      * COPYBOOK : INCT01F1 - APAC TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT01F1.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(16).
           05  INCT-CREATED-BY            PIC X(12).
           05  INCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCT-COUNTRY-CODE          PIC X(2).
           05  INCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCT-PERIL-CODE            PIC X(4).
           05  INCT-CARGO-CLASS           PIC X(4).
           05  INCT-PORT-OF-LOADING       PIC X(5).
           05  INCT-SETTLEMENT-DATE       PIC 9(8).
           05  INCT-SETTLEMENT-DATE-R REDEFINES INCT-SETTLEMENT-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-CURRENCY-CODE         PIC X(3).
           05  INCT-QUANTITY              PIC S9(9) COMP.
           05  INCT-FILLER          PIC X(29).
