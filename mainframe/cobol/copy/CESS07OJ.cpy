      * ==================================================================
      * COPYBOOK : CESS07OJ - IBERIA1STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS07OJ.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(10).
           05  CESS-PRIORITY              PIC S9(9) COMP.
           05  CESS-CREATED-TS            PIC X(26).
           05  CESS-REMARKS               PIC X(120).
           05  CESS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESS-COUNTRY-CODE          PIC X(2).
           05  CESS-SURVEYOR-REF          PIC X(12).
           05  CESS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESS-FILLER          PIC X(35).
