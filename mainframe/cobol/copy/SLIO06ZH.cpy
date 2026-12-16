      * ==================================================================
      * COPYBOOK : SLIO06ZH - NORDIC1OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO06ZH.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(10).
           05  SLIO-REMARKS               PIC X(120).
           05  SLIO-SURVEYOR-REF          PIC X(12).
           05  SLIO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIO-PERIL-CODE            PIC X(4).
           05  SLIO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIO-FILLER          PIC X(21).
