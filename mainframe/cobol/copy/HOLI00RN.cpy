      * ==================================================================
      * COPYBOOK : HOLI00RN - EMEA INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI00RN.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(10).
           05  HOLI-EXPIRY-DATE           PIC 9(8).
           05  HOLI-EXPIRY-DATE-R REDEFINES HOLI-EXPIRY-DATE.
               10  HOLI-YYYY  PIC 9(4).
               10  HOLI-MM    PIC 99.
               10  HOLI-DD    PIC 99.
           05  HOLI-REMARKS               PIC X(120).
           05  HOLI-CURRENCY-CODE         PIC X(3).
           05  HOLI-CARGO-CLASS           PIC X(4).
           05  HOLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLI-PRIORITY              PIC S9(9) COMP.
           05  HOLI-FILLER          PIC X(27).
