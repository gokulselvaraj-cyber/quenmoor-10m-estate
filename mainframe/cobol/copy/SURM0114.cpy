      * ==================================================================
      * COPYBOOK : SURM0114 - EMEA MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM0114.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(10).
           05  SURM-CURRENCY-CODE         PIC X(3).
           05  SURM-VESSEL-NAME           PIC X(40).
           05  SURM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURM-CREATED-BY            PIC X(12).
           05  SURM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURM-SETTLEMENT-DATE       PIC 9(8).
           05  SURM-SETTLEMENT-DATE-R REDEFINES SURM-SETTLEMENT-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-CREATED-TS            PIC X(26).
           05  SURM-SURVEYOR-REF          PIC X(12).
           05  SURM-FILLER          PIC X(32).
