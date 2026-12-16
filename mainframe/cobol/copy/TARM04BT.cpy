      * ==================================================================
      * COPYBOOK : TARM04BT - BALTIC MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM04BT.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(16).
           05  TARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARM-QUANTITY              PIC S9(9) COMP.
           05  TARM-SETTLEMENT-DATE       PIC 9(8).
           05  TARM-SETTLEMENT-DATE-R REDEFINES TARM-SETTLEMENT-DATE.
               10  TARM-YYYY  PIC 9(4).
               10  TARM-MM    PIC 99.
               10  TARM-DD    PIC 99.
           05  TARM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARM-REMARKS               PIC X(120).
           05  TARM-VOYAGE-REF            PIC X(16).
           05  TARM-PORT-OF-DISCHARGE     PIC X(5).
           05  TARM-PRIORITY              PIC S9(9) COMP.
           05  TARM-SURVEYOR-REF          PIC X(12).
           05  TARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARM-FILLER          PIC X(33).
