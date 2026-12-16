      * ==================================================================
      * COPYBOOK : SHIH02XA - IBERIA HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH02XA.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(16).
           05  SHIH-CURRENCY-CODE         PIC X(3).
           05  SHIH-CREATED-TS            PIC X(26).
           05  SHIH-INSURED-NAME          PIC X(60).
           05  SHIH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIH-EXPIRY-DATE           PIC 9(8).
           05  SHIH-EXPIRY-DATE-R REDEFINES SHIH-EXPIRY-DATE.
               10  SHIH-YYYY  PIC 9(4).
               10  SHIH-MM    PIC 99.
               10  SHIH-DD    PIC 99.
           05  SHIH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIH-PRIORITY              PIC S9(9) COMP.
           05  SHIH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIH-VOYAGE-REF            PIC X(16).
           05  SHIH-UPDATED-TS            PIC X(26).
           05  SHIH-SETTLEMENT-DATE       PIC 9(8).
           05  SHIH-SETTLEMENT-DATE-R REDEFINES SHIH-SETTLEMENT-DATE.
               10  SHIH-YYYY  PIC 9(4).
               10  SHIH-MM    PIC 99.
               10  SHIH-DD    PIC 99.
           05  SHIH-VESSEL-NAME           PIC X(40).
           05  SHIH-FILLER          PIC X(38).
