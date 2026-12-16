      * ==================================================================
      * COPYBOOK : INVM04EF - BALTIC MARINE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVM04EF.
           05  INVM-REC-TYPE        PIC X(2).
           05  INVM-INVOICE-NO            PIC X(12).
           05  INVM-MARINE-REF            PIC X(10).
           05  INVM-CANCELLED-FLAG        PIC X.
           05  INVM-VOYAGE-REF            PIC X(16).
           05  INVM-SETTLEMENT-DATE       PIC 9(8).
           05  INVM-SETTLEMENT-DATE-R REDEFINES INVM-SETTLEMENT-DATE.
               10  INVM-YYYY  PIC 9(4).
               10  INVM-MM    PIC 99.
               10  INVM-DD    PIC 99.
           05  INVM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVM-APPROVED-FLAG         PIC X.
           05  INVM-QUANTITY              PIC S9(9) COMP.
           05  INVM-CREATED-TS            PIC X(26).
           05  INVM-EXPIRY-DATE           PIC 9(8).
           05  INVM-EXPIRY-DATE-R REDEFINES INVM-EXPIRY-DATE.
               10  INVM-YYYY  PIC 9(4).
               10  INVM-MM    PIC 99.
               10  INVM-DD    PIC 99.
           05  INVM-FILLER          PIC X(31).
