      * ==================================================================
      * COPYBOOK : PERM05WJ - APAC1MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM05WJ.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(10).
           05  PERM-REMARKS               PIC X(120).
           05  PERM-CURRENCY-CODE         PIC X(3).
           05  PERM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERM-STATUS-CODE           PIC X(3).
           05  PERM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERM-INSURED-NAME          PIC X(60).
           05  PERM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERM-SETTLEMENT-DATE       PIC 9(8).
           05  PERM-SETTLEMENT-DATE-R REDEFINES PERM-SETTLEMENT-DATE.
               10  PERM-YYYY  PIC 9(4).
               10  PERM-MM    PIC 99.
               10  PERM-DD    PIC 99.
           05  PERM-FILLER          PIC X(35).
