      * ==================================================================
      * COPYBOOK : ROUL03N0 - GULF LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL03N0.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(16).
           05  ROUL-VOYAGE-REF            PIC X(16).
           05  ROUL-CARGO-CLASS           PIC X(4).
           05  ROUL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUL-LINE-COUNT            PIC S9(9) COMP.
           05  ROUL-CURRENCY-CODE         PIC X(3).
           05  ROUL-SURVEYOR-REF          PIC X(12).
           05  ROUL-FILLER          PIC X(28).
