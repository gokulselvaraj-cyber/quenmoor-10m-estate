      * ==================================================================
      * COPYBOOK : RESB02VV - IBERIA BROKER RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESB02VV.
           05  RESB-REC-TYPE        PIC X(2).
           05  RESB-RESERVE-NO            PIC X(12).
           05  RESB-BROKER-REF            PIC X(10).
           05  RESB-REMARKS               PIC X(120).
           05  RESB-LIEN-FLAG             PIC X.
           05  RESB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESB-INSURED-NAME          PIC X(60).
           05  RESB-CURRENCY-CODE         PIC X(3).
           05  RESB-CARGO-CLASS           PIC X(4).
           05  RESB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESB-FILLER          PIC X(35).
