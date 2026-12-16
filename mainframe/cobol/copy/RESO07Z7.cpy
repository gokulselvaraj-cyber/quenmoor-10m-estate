      * ==================================================================
      * COPYBOOK : RESO07Z7 - GULF1OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO07Z7.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(10).
           05  RESO-VESSEL-NAME           PIC X(40).
           05  RESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESO-CARGO-CLASS           PIC X(4).
           05  RESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESO-SETTLEMENT-DATE       PIC 9(8).
           05  RESO-SETTLEMENT-DATE-R REDEFINES RESO-SETTLEMENT-DATE.
               10  RESO-YYYY  PIC 9(4).
               10  RESO-MM    PIC 99.
               10  RESO-DD    PIC 99.
           05  RESO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESO-PERIL-CODE            PIC X(4).
           05  RESO-PORT-OF-LOADING       PIC X(5).
           05  RESO-STATUS-CODE           PIC X(3).
           05  RESO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESO-FILLER          PIC X(35).
