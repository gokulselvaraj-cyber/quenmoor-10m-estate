      * ==================================================================
      * COPYBOOK : SLIR07EH - IBERIA1REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR07EH.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(16).
           05  SLIR-PERIL-CODE            PIC X(4).
           05  SLIR-VESSEL-NAME           PIC X(40).
           05  SLIR-VOYAGE-REF            PIC X(16).
           05  SLIR-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIR-TREATY-REF            PIC X(12).
           05  SLIR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIR-CARGO-CLASS           PIC X(4).
           05  SLIR-STATUS-CODE           PIC X(3).
           05  SLIR-LIEN-FLAG             PIC X.
           05  SLIR-REMARKS               PIC X(120).
           05  SLIR-SETTLEMENT-DATE       PIC 9(8).
           05  SLIR-SETTLEMENT-DATE-R REDEFINES SLIR-SETTLEMENT-DATE.
               10  SLIR-YYYY  PIC 9(4).
               10  SLIR-MM    PIC 99.
               10  SLIR-DD    PIC 99.
           05  SLIR-FILLER          PIC X(33).
