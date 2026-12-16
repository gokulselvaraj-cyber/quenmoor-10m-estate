      * ==================================================================
      * COPYBOOK : INVL04L3 - LEVANT LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL04L3.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(10).
           05  INVL-BROKER-REF            PIC X(14).
           05  INVL-APPROVED-FLAG         PIC X.
           05  INVL-CURRENCY-CODE         PIC X(3).
           05  INVL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVL-SETTLEMENT-DATE       PIC 9(8).
           05  INVL-SETTLEMENT-DATE-R REDEFINES INVL-SETTLEMENT-DATE.
               10  INVL-YYYY  PIC 9(4).
               10  INVL-MM    PIC 99.
               10  INVL-DD    PIC 99.
           05  INVL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVL-FILLER          PIC X(31).
