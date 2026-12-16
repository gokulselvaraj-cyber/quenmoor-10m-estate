      * ==================================================================
      * COPYBOOK : TARM073T - NORDIC1MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM073T.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(16).
           05  TARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARM-CURRENCY-CODE         PIC X(3).
           05  TARM-QUANTITY              PIC S9(9) COMP.
           05  TARM-INSURED-NAME          PIC X(60).
           05  TARM-COUNTRY-CODE          PIC X(2).
           05  TARM-BROKER-REF            PIC X(14).
           05  TARM-FILLER          PIC X(33).
