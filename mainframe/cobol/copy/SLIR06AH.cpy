      * ==================================================================
      * COPYBOOK : SLIR06AH - AMER1REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR06AH.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(10).
           05  SLIR-QUANTITY              PIC S9(9) COMP.
           05  SLIR-SURVEYOR-REF          PIC X(12).
           05  SLIR-REMARKS               PIC X(120).
           05  SLIR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIR-LINE-COUNT            PIC S9(9) COMP.
           05  SLIR-PERIL-CODE            PIC X(4).
           05  SLIR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIR-VOYAGE-REF            PIC X(16).
           05  SLIR-FILLER          PIC X(33).
