      * ==================================================================
      * COPYBOOK : CARB07UK - GULF1BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB07UK.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(10).
           05  CARB-QUANTITY              PIC S9(9) COMP.
           05  CARB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARB-VESSEL-NAME           PIC X(40).
           05  CARB-SURVEYOR-REF          PIC X(12).
           05  CARB-CURRENCY-CODE         PIC X(3).
           05  CARB-CREATED-TS            PIC X(26).
           05  CARB-LIEN-FLAG             PIC X.
           05  CARB-STATUS-CODE           PIC X(3).
           05  CARB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARB-INSURED-NAME          PIC X(60).
           05  CARB-SETTLEMENT-DATE       PIC 9(8).
           05  CARB-SETTLEMENT-DATE-R REDEFINES CARB-SETTLEMENT-DATE.
               10  CARB-YYYY  PIC 9(4).
               10  CARB-MM    PIC 99.
               10  CARB-DD    PIC 99.
           05  CARB-FILLER          PIC X(36).
