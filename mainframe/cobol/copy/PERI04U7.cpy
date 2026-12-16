      * ==================================================================
      * COPYBOOK : PERI04U7 - LEVANT INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI04U7.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(12).
           05  PERI-SURVEYOR-REF          PIC X(12).
           05  PERI-CURRENCY-CODE         PIC X(3).
           05  PERI-SETTLEMENT-DATE       PIC 9(8).
           05  PERI-SETTLEMENT-DATE-R REDEFINES PERI-SETTLEMENT-DATE.
               10  PERI-YYYY  PIC 9(4).
               10  PERI-MM    PIC 99.
               10  PERI-DD    PIC 99.
           05  PERI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERI-LINE-COUNT            PIC S9(9) COMP.
           05  PERI-CARGO-CLASS           PIC X(4).
           05  PERI-STATUS-CODE           PIC X(3).
           05  PERI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERI-PERIL-CODE            PIC X(4).
           05  PERI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERI-FILLER          PIC X(23).
