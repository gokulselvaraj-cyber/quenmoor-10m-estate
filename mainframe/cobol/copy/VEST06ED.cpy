      * ==================================================================
      * COPYBOOK : VEST06ED - AMER1TRANSIT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VEST06ED.
           05  VEST-REC-TYPE        PIC X(2).
           05  VEST-VESSEL-NO             PIC X(12).
           05  VEST-TRANSIT-REF           PIC X(16).
           05  VEST-PRIORITY              PIC S9(9) COMP.
           05  VEST-STATUS-CODE           PIC X(3).
           05  VEST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VEST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VEST-SETTLEMENT-DATE       PIC 9(8).
           05  VEST-SETTLEMENT-DATE-R REDEFINES VEST-SETTLEMENT-DATE.
               10  VEST-YYYY  PIC 9(4).
               10  VEST-MM    PIC 99.
               10  VEST-DD    PIC 99.
           05  VEST-CARGO-CLASS           PIC X(4).
           05  VEST-PORT-OF-LOADING       PIC X(5).
           05  VEST-FILLER          PIC X(29).
