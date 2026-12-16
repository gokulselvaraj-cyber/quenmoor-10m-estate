      * ==================================================================
      * COPYBOOK : VOYB04BC - BALTIC BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB04BC.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(12).
           05  VOYB-REMARKS               PIC X(120).
           05  VOYB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYB-TREATY-REF            PIC X(12).
           05  VOYB-QUANTITY              PIC S9(9) COMP.
           05  VOYB-CURRENCY-CODE         PIC X(3).
           05  VOYB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYB-CARGO-CLASS           PIC X(4).
           05  VOYB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYB-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYB-CREATED-BY            PIC X(12).
           05  VOYB-FILLER          PIC X(16).
