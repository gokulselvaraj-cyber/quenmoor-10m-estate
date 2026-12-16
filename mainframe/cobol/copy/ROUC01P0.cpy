      * ==================================================================
      * COPYBOOK : ROUC01P0 - AMER CARGO ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUC01P0.
           05  ROUC-REC-TYPE        PIC X(2).
           05  ROUC-ROUTE-NO              PIC X(12).
           05  ROUC-CARGO-REF             PIC X(10).
           05  ROUC-CONTACT-EMAIL         PIC X(80).
           05  ROUC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUC-LINE-COUNT            PIC S9(9) COMP.
           05  ROUC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUC-VOYAGE-REF            PIC X(16).
           05  ROUC-CURRENCY-CODE         PIC X(3).
           05  ROUC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUC-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUC-FILLER          PIC X(28).
