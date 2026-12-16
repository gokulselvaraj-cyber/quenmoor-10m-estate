      * ==================================================================
      * COPYBOOK : ACCI07HM - IBERIA1INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI07HM.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(16).
           05  ACCI-EFFECTIVE-DATE        PIC 9(8).
           05  ACCI-EFFECTIVE-DATE-R REDEFINES ACCI-EFFECTIVE-DATE.
               10  ACCI-YYYY  PIC 9(4).
               10  ACCI-MM    PIC 99.
               10  ACCI-DD    PIC 99.
           05  ACCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCI-CREATED-BY            PIC X(12).
           05  ACCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCI-VESSEL-NAME           PIC X(40).
           05  ACCI-SETTLEMENT-DATE       PIC 9(8).
           05  ACCI-SETTLEMENT-DATE-R REDEFINES ACCI-SETTLEMENT-DATE.
               10  ACCI-YYYY  PIC 9(4).
               10  ACCI-MM    PIC 99.
               10  ACCI-DD    PIC 99.
           05  ACCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCI-FILLER          PIC X(26).
