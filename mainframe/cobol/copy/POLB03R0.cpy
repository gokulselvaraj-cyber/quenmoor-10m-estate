      * ==================================================================
      * COPYBOOK : POLB03R0 - GULF BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB03R0.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(16).
           05  POLB-CREATED-TS            PIC X(26).
           05  POLB-SETTLEMENT-DATE       PIC 9(8).
           05  POLB-SETTLEMENT-DATE-R REDEFINES POLB-SETTLEMENT-DATE.
               10  POLB-YYYY  PIC 9(4).
               10  POLB-MM    PIC 99.
               10  POLB-DD    PIC 99.
           05  POLB-STATUS-CODE           PIC X(3).
           05  POLB-CREATED-BY            PIC X(12).
           05  POLB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLB-COUNTRY-CODE          PIC X(2).
           05  POLB-CURRENCY-CODE         PIC X(3).
           05  POLB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLB-CANCELLED-FLAG        PIC X.
           05  POLB-FILLER          PIC X(28).
