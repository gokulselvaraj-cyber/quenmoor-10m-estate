      * ==================================================================
      * COPYBOOK : INSC073F - NORDIC1CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC073F.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-APPROVED-FLAG         PIC X.
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-CURRENCY-CODE         PIC X(3).
           05  INSC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-LIEN-FLAG             PIC X.
           05  INSC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSC-UPDATED-TS            PIC X(26).
           05  INSC-PRIORITY              PIC S9(9) COMP.
           05  INSC-FILLER          PIC X(19).
