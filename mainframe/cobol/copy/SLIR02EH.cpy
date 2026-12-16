      * ==================================================================
      * COPYBOOK : SLIR02EH - NORDIC REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR02EH.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(10).
           05  SLIR-APPROVED-FLAG         PIC X.
           05  SLIR-QUANTITY              PIC S9(9) COMP.
           05  SLIR-BROKER-REF            PIC X(14).
           05  SLIR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIR-CARGO-CLASS           PIC X(4).
           05  SLIR-VOYAGE-REF            PIC X(16).
           05  SLIR-CURRENCY-CODE         PIC X(3).
           05  SLIR-FILLER          PIC X(33).
