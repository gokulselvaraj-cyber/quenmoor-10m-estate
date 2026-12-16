      * ==================================================================
      * COPYBOOK : INVM02QF - NORDIC MARINE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVM02QF.
           05  INVM-REC-TYPE        PIC X(2).
           05  INVM-INVOICE-NO            PIC X(12).
           05  INVM-MARINE-REF            PIC X(10).
           05  INVM-REMARKS               PIC X(120).
           05  INVM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVM-STATUS-CODE           PIC X(3).
           05  INVM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVM-TREATY-REF            PIC X(12).
           05  INVM-VOYAGE-REF            PIC X(16).
           05  INVM-CREATED-TS            PIC X(26).
           05  INVM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVM-COUNTRY-CODE          PIC X(2).
           05  INVM-FILLER          PIC X(31).
