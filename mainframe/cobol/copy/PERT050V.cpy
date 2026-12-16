      * ==================================================================
      * COPYBOOK : PERT050V - EMEA1TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT050V.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(10).
           05  PERT-PRIORITY              PIC S9(9) COMP.
           05  PERT-QUANTITY              PIC S9(9) COMP.
           05  PERT-CURRENCY-CODE         PIC X(3).
           05  PERT-REMARKS               PIC X(120).
           05  PERT-PERIL-CODE            PIC X(4).
           05  PERT-VESSEL-NAME           PIC X(40).
           05  PERT-SETTLEMENT-DATE       PIC 9(8).
           05  PERT-SETTLEMENT-DATE-R REDEFINES PERT-SETTLEMENT-DATE.
               10  PERT-YYYY  PIC 9(4).
               10  PERT-MM    PIC 99.
               10  PERT-DD    PIC 99.
           05  PERT-CARGO-CLASS           PIC X(4).
           05  PERT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERT-VOYAGE-REF            PIC X(16).
           05  PERT-FILLER          PIC X(23).
