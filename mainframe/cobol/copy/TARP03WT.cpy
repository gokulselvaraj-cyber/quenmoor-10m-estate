      * ==================================================================
      * COPYBOOK : TARP03WT - BALTIC PROJECT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARP03WT.
           05  TARP-REC-TYPE        PIC X(2).
           05  TARP-TARIFF-NO             PIC X(12).
           05  TARP-PROJECT-REF           PIC X(10).
           05  TARP-SETTLEMENT-DATE       PIC 9(8).
           05  TARP-SETTLEMENT-DATE-R REDEFINES TARP-SETTLEMENT-DATE.
               10  TARP-YYYY  PIC 9(4).
               10  TARP-MM    PIC 99.
               10  TARP-DD    PIC 99.
           05  TARP-CARGO-CLASS           PIC X(4).
           05  TARP-STATUS-CODE           PIC X(3).
           05  TARP-TREATY-REF            PIC X(12).
           05  TARP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARP-REMARKS               PIC X(120).
           05  TARP-PRIORITY              PIC S9(9) COMP.
           05  TARP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARP-CREATED-TS            PIC X(26).
           05  TARP-FILLER          PIC X(21).
