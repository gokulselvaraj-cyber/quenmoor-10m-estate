      * ==================================================================
      * COPYBOOK : SLIR006H - REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR006H.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(16).
           05  SLIR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIR-PERIL-CODE            PIC X(4).
           05  SLIR-CARGO-CLASS           PIC X(4).
           05  SLIR-CONTACT-EMAIL         PIC X(80).
           05  SLIR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIR-VESSEL-NAME           PIC X(40).
           05  SLIR-SETTLEMENT-DATE       PIC 9(8).
           05  SLIR-SETTLEMENT-DATE-R REDEFINES SLIR-SETTLEMENT-DATE.
               10  SLIR-YYYY  PIC 9(4).
               10  SLIR-MM    PIC 99.
               10  SLIR-DD    PIC 99.
           05  SLIR-APPROVED-FLAG         PIC X.
           05  SLIR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIR-FILLER          PIC X(33).
