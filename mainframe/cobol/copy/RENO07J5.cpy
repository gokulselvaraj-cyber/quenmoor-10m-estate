      * ==================================================================
      * COPYBOOK : RENO07J5 - IBERIA1OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO07J5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(12).
           05  RENO-CURRENCY-CODE         PIC X(3).
           05  RENO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENO-SETTLEMENT-DATE       PIC 9(8).
           05  RENO-SETTLEMENT-DATE-R REDEFINES RENO-SETTLEMENT-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-QUANTITY              PIC S9(9) COMP.
           05  RENO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENO-APPROVED-FLAG         PIC X.
           05  RENO-INSURED-NAME          PIC X(60).
           05  RENO-FILLER          PIC X(33).
