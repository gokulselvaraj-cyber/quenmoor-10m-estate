      * ==================================================================
      * COPYBOOK : CARP01JW - APAC PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP01JW.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(16).
           05  CARP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARP-SETTLEMENT-DATE       PIC 9(8).
           05  CARP-SETTLEMENT-DATE-R REDEFINES CARP-SETTLEMENT-DATE.
               10  CARP-YYYY  PIC 9(4).
               10  CARP-MM    PIC 99.
               10  CARP-DD    PIC 99.
           05  CARP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARP-VESSEL-NAME           PIC X(40).
           05  CARP-UPDATED-TS            PIC X(26).
           05  CARP-INSURED-NAME          PIC X(60).
           05  CARP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARP-PRIORITY              PIC S9(9) COMP.
           05  CARP-QUANTITY              PIC S9(9) COMP.
           05  CARP-FILLER          PIC X(36).
