      * ==================================================================
      * COPYBOOK : POLP00SC - EMEA PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP00SC.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(12).
           05  POLP-CREATED-TS            PIC X(26).
           05  POLP-LINE-COUNT            PIC S9(9) COMP.
           05  POLP-COUNTRY-CODE          PIC X(2).
           05  POLP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLP-CURRENCY-CODE         PIC X(3).
           05  POLP-INSURED-NAME          PIC X(60).
           05  POLP-FILLER          PIC X(28).
