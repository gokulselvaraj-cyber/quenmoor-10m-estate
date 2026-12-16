      * ==================================================================
      * COPYBOOK : CANB07Y6 - GULF1BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB07Y6.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(16).
           05  CANB-QUANTITY              PIC S9(9) COMP.
           05  CANB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANB-EFFECTIVE-DATE        PIC 9(8).
           05  CANB-EFFECTIVE-DATE-R REDEFINES CANB-EFFECTIVE-DATE.
               10  CANB-YYYY  PIC 9(4).
               10  CANB-MM    PIC 99.
               10  CANB-DD    PIC 99.
           05  CANB-VOYAGE-REF            PIC X(16).
           05  CANB-INSURED-NAME          PIC X(60).
           05  CANB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANB-FILLER          PIC X(22).
