      * ==================================================================
      * COPYBOOK : LIMF05EQ - EMEA1FLEET LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMF05EQ.
           05  LIMF-REC-TYPE        PIC X(2).
           05  LIMF-LIMIT-NO              PIC X(12).
           05  LIMF-FLEET-REF             PIC X(16).
           05  LIMF-UPDATED-TS            PIC X(26).
           05  LIMF-REMARKS               PIC X(120).
           05  LIMF-COUNTRY-CODE          PIC X(2).
           05  LIMF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMF-CREATED-BY            PIC X(12).
           05  LIMF-STATUS-CODE           PIC X(3).
           05  LIMF-FILLER          PIC X(18).
