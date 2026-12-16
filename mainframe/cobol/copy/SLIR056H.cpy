      * ==================================================================
      * COPYBOOK : SLIR056H - EMEA1REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR056H.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(16).
           05  SLIR-LIEN-FLAG             PIC X.
           05  SLIR-PORT-OF-LOADING       PIC X(5).
           05  SLIR-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIR-COUNTRY-CODE          PIC X(2).
           05  SLIR-INSURED-NAME          PIC X(60).
           05  SLIR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIR-CARGO-CLASS           PIC X(4).
           05  SLIR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIR-FILLER          PIC X(33).
