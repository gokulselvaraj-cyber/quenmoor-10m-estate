      * ==================================================================
      * COPYBOOK : INVB06E3 - AMER1BROKER INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVB06E3.
           05  INVB-REC-TYPE        PIC X(2).
           05  INVB-INVOICE-NO            PIC X(12).
           05  INVB-BROKER-REF            PIC X(16).
           05  INVB-QUANTITY              PIC S9(9) COMP.
           05  INVB-PORT-OF-LOADING       PIC X(5).
           05  INVB-CREATED-TS            PIC X(26).
           05  INVB-APPROVED-FLAG         PIC X.
           05  INVB-UPDATED-TS            PIC X(26).
           05  INVB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVB-INSURED-NAME          PIC X(60).
           05  INVB-EXPIRY-DATE           PIC 9(8).
           05  INVB-EXPIRY-DATE-R REDEFINES INVB-EXPIRY-DATE.
               10  INVB-YYYY  PIC 9(4).
               10  INVB-MM    PIC 99.
               10  INVB-DD    PIC 99.
           05  INVB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVB-FILLER          PIC X(19).
