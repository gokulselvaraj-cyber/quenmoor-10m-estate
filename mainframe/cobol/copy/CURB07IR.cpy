      * ==================================================================
      * COPYBOOK : CURB07IR - IBERIA1BROKER CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURB07IR.
           05  CURB-REC-TYPE        PIC X(2).
           05  CURB-CURRENCY-NO           PIC X(12).
           05  CURB-BROKER-REF            PIC X(10).
           05  CURB-UPDATED-TS            PIC X(26).
           05  CURB-SURVEYOR-REF          PIC X(12).
           05  CURB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURB-PORT-OF-LOADING       PIC X(5).
           05  CURB-PERIL-CODE            PIC X(4).
           05  CURB-VESSEL-NAME           PIC X(40).
           05  CURB-CREATED-TS            PIC X(26).
           05  CURB-EXPIRY-DATE           PIC 9(8).
           05  CURB-EXPIRY-DATE-R REDEFINES CURB-EXPIRY-DATE.
               10  CURB-YYYY  PIC 9(4).
               10  CURB-MM    PIC 99.
               10  CURB-DD    PIC 99.
           05  CURB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURB-FILLER          PIC X(19).
