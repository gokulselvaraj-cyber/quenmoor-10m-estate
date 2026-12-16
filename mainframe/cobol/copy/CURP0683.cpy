      * ==================================================================
      * COPYBOOK : CURP0683 - AMER1PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP0683.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(16).
           05  CURP-CURRENCY-CODE         PIC X(3).
           05  CURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURP-EXPIRY-DATE           PIC 9(8).
           05  CURP-EXPIRY-DATE-R REDEFINES CURP-EXPIRY-DATE.
               10  CURP-YYYY  PIC 9(4).
               10  CURP-MM    PIC 99.
               10  CURP-DD    PIC 99.
           05  CURP-PORT-OF-LOADING       PIC X(5).
           05  CURP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURP-APPROVED-FLAG         PIC X.
           05  CURP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURP-CREATED-BY            PIC X(12).
           05  CURP-PORT-OF-DISCHARGE     PIC X(5).
           05  CURP-SETTLEMENT-DATE       PIC 9(8).
           05  CURP-SETTLEMENT-DATE-R REDEFINES CURP-SETTLEMENT-DATE.
               10  CURP-YYYY  PIC 9(4).
               10  CURP-MM    PIC 99.
               10  CURP-DD    PIC 99.
           05  CURP-FILLER          PIC X(19).
