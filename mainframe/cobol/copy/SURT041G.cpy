      * ==================================================================
      * COPYBOOK : SURT041G - BALTIC TRANSIT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURT041G.
           05  SURT-REC-TYPE        PIC X(2).
           05  SURT-SURVEYOR-NO           PIC X(12).
           05  SURT-TRANSIT-REF           PIC X(10).
           05  SURT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURT-LINE-COUNT            PIC S9(9) COMP.
           05  SURT-STATUS-CODE           PIC X(3).
           05  SURT-UPDATED-TS            PIC X(26).
           05  SURT-PERIL-CODE            PIC X(4).
           05  SURT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURT-REMARKS               PIC X(120).
           05  SURT-FILLER          PIC X(20).
