      * ==================================================================
      * COPYBOOK : SLIR01UH - AMER REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR01UH.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(10).
           05  SLIR-BROKER-REF            PIC X(14).
           05  SLIR-CREATED-TS            PIC X(26).
           05  SLIR-VOYAGE-REF            PIC X(16).
           05  SLIR-EXPIRY-DATE           PIC 9(8).
           05  SLIR-EXPIRY-DATE-R REDEFINES SLIR-EXPIRY-DATE.
               10  SLIR-YYYY  PIC 9(4).
               10  SLIR-MM    PIC 99.
               10  SLIR-DD    PIC 99.
           05  SLIR-COUNTRY-CODE          PIC X(2).
           05  SLIR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIR-SETTLEMENT-DATE       PIC 9(8).
           05  SLIR-SETTLEMENT-DATE-R REDEFINES SLIR-SETTLEMENT-DATE.
               10  SLIR-YYYY  PIC 9(4).
               10  SLIR-MM    PIC 99.
               10  SLIR-DD    PIC 99.
           05  SLIR-FILLER          PIC X(33).
