      * ==================================================================
      * COPYBOOK : QUOP0052 - PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP0052.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(10).
           05  QUOP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOP-VESSEL-NAME           PIC X(40).
           05  QUOP-CARGO-CLASS           PIC X(4).
           05  QUOP-CREATED-BY            PIC X(12).
           05  QUOP-PRIORITY              PIC S9(9) COMP.
           05  QUOP-CURRENCY-CODE         PIC X(3).
           05  QUOP-REMARKS               PIC X(120).
           05  QUOP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOP-QUANTITY              PIC S9(9) COMP.
           05  QUOP-FILLER          PIC X(30).
