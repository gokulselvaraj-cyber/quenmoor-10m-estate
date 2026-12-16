      * ==================================================================
      * COPYBOOK : SLIR03IH - GULF REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR03IH.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(12).
           05  SLIR-APPROVED-FLAG         PIC X.
           05  SLIR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIR-CREATED-BY            PIC X(12).
           05  SLIR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIR-TREATY-REF            PIC X(12).
           05  SLIR-SURVEYOR-REF          PIC X(12).
           05  SLIR-VOYAGE-REF            PIC X(16).
           05  SLIR-EFFECTIVE-DATE        PIC 9(8).
           05  SLIR-EFFECTIVE-DATE-R REDEFINES SLIR-EFFECTIVE-DATE.
               10  SLIR-YYYY  PIC 9(4).
               10  SLIR-MM    PIC 99.
               10  SLIR-DD    PIC 99.
           05  SLIR-LINE-COUNT            PIC S9(9) COMP.
           05  SLIR-EXPIRY-DATE           PIC 9(8).
           05  SLIR-EXPIRY-DATE-R REDEFINES SLIR-EXPIRY-DATE.
               10  SLIR-YYYY  PIC 9(4).
               10  SLIR-MM    PIC 99.
               10  SLIR-DD    PIC 99.
           05  SLIR-UPDATED-TS            PIC X(26).
           05  SLIR-FILLER          PIC X(33).
