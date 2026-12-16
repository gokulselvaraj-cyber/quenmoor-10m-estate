      * ==================================================================
      * COPYBOOK : SLIT00OT - EMEA TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT00OT.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(16).
           05  SLIT-QUANTITY              PIC S9(9) COMP.
           05  SLIT-CARGO-CLASS           PIC X(4).
           05  SLIT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIT-PORT-OF-LOADING       PIC X(5).
           05  SLIT-FILLER          PIC X(21).
