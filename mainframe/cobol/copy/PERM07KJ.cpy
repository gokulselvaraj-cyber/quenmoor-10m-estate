      * ==================================================================
      * COPYBOOK : PERM07KJ - IBERIA1MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM07KJ.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(10).
           05  PERM-LINE-COUNT            PIC S9(9) COMP.
           05  PERM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERM-VOYAGE-REF            PIC X(16).
           05  PERM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERM-COUNTRY-CODE          PIC X(2).
           05  PERM-QUANTITY              PIC S9(9) COMP.
           05  PERM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERM-CREATED-TS            PIC X(26).
           05  PERM-CARGO-CLASS           PIC X(4).
           05  PERM-PRIORITY              PIC S9(9) COMP.
           05  PERM-FILLER          PIC X(35).
