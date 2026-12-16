      * ==================================================================
      * COPYBOOK : SLIR05QH - APAC1REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR05QH.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(16).
           05  SLIR-EFFECTIVE-DATE        PIC 9(8).
           05  SLIR-EFFECTIVE-DATE-R REDEFINES SLIR-EFFECTIVE-DATE.
               10  SLIR-YYYY  PIC 9(4).
               10  SLIR-MM    PIC 99.
               10  SLIR-DD    PIC 99.
           05  SLIR-CREATED-TS            PIC X(26).
           05  SLIR-CARGO-CLASS           PIC X(4).
           05  SLIR-APPROVED-FLAG         PIC X.
           05  SLIR-CREATED-BY            PIC X(12).
           05  SLIR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIR-TREATY-REF            PIC X(12).
           05  SLIR-FILLER          PIC X(33).
