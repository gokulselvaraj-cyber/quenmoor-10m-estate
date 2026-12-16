      * ==================================================================
      * COPYBOOK : PORB0702 - NORDIC1BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB0702.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(10).
           05  PORB-VOYAGE-REF            PIC X(16).
           05  PORB-COUNTRY-CODE          PIC X(2).
           05  PORB-QUANTITY              PIC S9(9) COMP.
           05  PORB-EFFECTIVE-DATE        PIC 9(8).
           05  PORB-EFFECTIVE-DATE-R REDEFINES PORB-EFFECTIVE-DATE.
               10  PORB-YYYY  PIC 9(4).
               10  PORB-MM    PIC 99.
               10  PORB-DD    PIC 99.
           05  PORB-CARGO-CLASS           PIC X(4).
           05  PORB-REMARKS               PIC X(120).
           05  PORB-SETTLEMENT-DATE       PIC 9(8).
           05  PORB-SETTLEMENT-DATE-R REDEFINES PORB-SETTLEMENT-DATE.
               10  PORB-YYYY  PIC 9(4).
               10  PORB-MM    PIC 99.
               10  PORB-DD    PIC 99.
           05  PORB-UPDATED-TS            PIC X(26).
           05  PORB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-INSURED-NAME          PIC X(60).
           05  PORB-FILLER          PIC X(18).
