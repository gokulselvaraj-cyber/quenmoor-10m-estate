      * ==================================================================
      * COPYBOOK : CURB00AR - BROKER CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURB00AR.
           05  CURB-REC-TYPE        PIC X(2).
           05  CURB-CURRENCY-NO           PIC X(12).
           05  CURB-BROKER-REF            PIC X(16).
           05  CURB-SETTLEMENT-DATE       PIC 9(8).
           05  CURB-SETTLEMENT-DATE-R REDEFINES CURB-SETTLEMENT-DATE.
               10  CURB-YYYY  PIC 9(4).
               10  CURB-MM    PIC 99.
               10  CURB-DD    PIC 99.
           05  CURB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURB-QUANTITY              PIC S9(9) COMP.
           05  CURB-CARGO-CLASS           PIC X(4).
           05  CURB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURB-TREATY-REF            PIC X(12).
           05  CURB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURB-FILLER          PIC X(19).
