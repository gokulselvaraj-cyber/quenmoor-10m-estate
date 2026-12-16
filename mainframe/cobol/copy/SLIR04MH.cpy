      * ==================================================================
      * COPYBOOK : SLIR04MH - LEVANT REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR04MH.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(10).
           05  SLIR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIR-REMARKS               PIC X(120).
           05  SLIR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIR-LIEN-FLAG             PIC X.
           05  SLIR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIR-BROKER-REF            PIC X(14).
           05  SLIR-CONTACT-EMAIL         PIC X(80).
           05  SLIR-CANCELLED-FLAG        PIC X.
           05  SLIR-QUANTITY              PIC S9(9) COMP.
           05  SLIR-FILLER          PIC X(33).
