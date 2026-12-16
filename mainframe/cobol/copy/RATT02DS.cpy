      * ==================================================================
      * COPYBOOK : RATT02DS - NORDIC TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT02DS.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(16).
           05  RATT-VESSEL-NAME           PIC X(40).
           05  RATT-CURRENCY-CODE         PIC X(3).
           05  RATT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATT-BROKER-REF            PIC X(14).
           05  RATT-TREATY-REF            PIC X(12).
           05  RATT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATT-CREATED-TS            PIC X(26).
           05  RATT-PRIORITY              PIC S9(9) COMP.
           05  RATT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATT-FILLER          PIC X(32).
