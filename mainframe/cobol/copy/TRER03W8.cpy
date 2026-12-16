      * ==================================================================
      * COPYBOOK : TRER03W8 - BALTIC REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER03W8.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(10).
           05  TRER-TREATY-REF            PIC X(12).
           05  TRER-CREATED-BY            PIC X(12).
           05  TRER-CURRENCY-CODE         PIC X(3).
           05  TRER-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TRER-QUANTITY              PIC S9(9) COMP.
           05  TRER-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TRER-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TRER-SETTLEMENT-DATE       PIC 9(8).
           05  TRER-SETTLEMENT-DATE-R REDEFINES TRER-SETTLEMENT-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-FILLER          PIC X(24).
