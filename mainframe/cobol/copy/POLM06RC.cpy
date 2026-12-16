      * ==================================================================
      * COPYBOOK : POLM06RC - NORDIC1MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM06RC.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(10).
           05  POLM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLM-QUANTITY              PIC S9(9) COMP.
           05  POLM-UPDATED-TS            PIC X(26).
           05  POLM-LIEN-FLAG             PIC X.
           05  POLM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLM-SETTLEMENT-DATE       PIC 9(8).
           05  POLM-SETTLEMENT-DATE-R REDEFINES POLM-SETTLEMENT-DATE.
               10  POLM-YYYY  PIC 9(4).
               10  POLM-MM    PIC 99.
               10  POLM-DD    PIC 99.
           05  POLM-CREATED-BY            PIC X(12).
           05  POLM-CURRENCY-CODE         PIC X(3).
           05  POLM-EFFECTIVE-DATE        PIC 9(8).
           05  POLM-EFFECTIVE-DATE-R REDEFINES POLM-EFFECTIVE-DATE.
               10  POLM-YYYY  PIC 9(4).
               10  POLM-MM    PIC 99.
               10  POLM-DD    PIC 99.
           05  POLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLM-FILLER          PIC X(16).
