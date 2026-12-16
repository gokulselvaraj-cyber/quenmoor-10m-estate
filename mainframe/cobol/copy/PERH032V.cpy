      * ==================================================================
      * COPYBOOK : PERH032V - IBERIA HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH032V.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(10).
           05  PERH-CARGO-CLASS           PIC X(4).
           05  PERH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERH-TREATY-REF            PIC X(12).
           05  PERH-CREATED-BY            PIC X(12).
           05  PERH-UPDATED-TS            PIC X(26).
           05  PERH-PERIL-CODE            PIC X(4).
           05  PERH-CURRENCY-CODE         PIC X(3).
           05  PERH-LINE-COUNT            PIC S9(9) COMP.
           05  PERH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERH-SETTLEMENT-DATE       PIC 9(8).
           05  PERH-SETTLEMENT-DATE-R REDEFINES PERH-SETTLEMENT-DATE.
               10  PERH-YYYY  PIC 9(4).
               10  PERH-MM    PIC 99.
               10  PERH-DD    PIC 99.
           05  PERH-FILLER          PIC X(23).
