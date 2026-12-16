      * ==================================================================
      * COPYBOOK : RATF00AS - FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF00AS.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(12).
           05  RATF-UPDATED-TS            PIC X(26).
           05  RATF-INSURED-NAME          PIC X(60).
           05  RATF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATF-LINE-COUNT            PIC S9(9) COMP.
           05  RATF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATF-STATUS-CODE           PIC X(3).
           05  RATF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATF-FILLER          PIC X(20).
