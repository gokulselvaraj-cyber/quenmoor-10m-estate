      * ==================================================================
      * COPYBOOK : POLH029O - NORDIC HULL POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLH029O.
           05  POLH-REC-TYPE        PIC X(2).
           05  POLH-POLICY-NO             PIC X(12).
           05  POLH-HULL-REF              PIC X(12).
           05  POLH-PERIL-CODE            PIC X(4).
           05  POLH-LINE-COUNT            PIC S9(9) COMP.
           05  POLH-STATUS-CODE           PIC X(3).
           05  POLH-UPDATED-TS            PIC X(26).
           05  POLH-VOYAGE-REF            PIC X(16).
           05  POLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLH-INSURED-NAME          PIC X(60).
           05  POLH-QUANTITY              PIC S9(9) COMP.
           05  POLH-SETTLEMENT-DATE       PIC 9(8).
           05  POLH-SETTLEMENT-DATE-R REDEFINES POLH-SETTLEMENT-DATE.
               10  POLH-YYYY  PIC 9(4).
               10  POLH-MM    PIC 99.
               10  POLH-DD    PIC 99.
           05  POLH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLH-FILLER          PIC X(28).
