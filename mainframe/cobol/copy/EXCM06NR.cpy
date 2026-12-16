      * ==================================================================
      * COPYBOOK : EXCM06NR - AMER1MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM06NR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-LINE-COUNT            PIC S9(9) COMP.
           05  EXCM-CARGO-CLASS           PIC X(4).
           05  EXCM-CREATED-BY            PIC X(12).
           05  EXCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCM-EFFECTIVE-DATE        PIC 9(8).
           05  EXCM-EFFECTIVE-DATE-R REDEFINES EXCM-EFFECTIVE-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-PERIL-CODE            PIC X(4).
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-FILLER          PIC X(31).
