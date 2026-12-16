      * ==================================================================
      * COPYBOOK : ROUR01IC - APAC REINSURANCE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUR01IC.
           05  ROUR-REC-TYPE        PIC X(2).
           05  ROUR-ROUTE-NO              PIC X(12).
           05  ROUR-REINSURANCE-REF       PIC X(16).
           05  ROUR-INSURED-NAME          PIC X(60).
           05  ROUR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUR-PERIL-CODE            PIC X(4).
           05  ROUR-PRIORITY              PIC S9(9) COMP.
           05  ROUR-LINE-COUNT            PIC S9(9) COMP.
           05  ROUR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUR-VOYAGE-REF            PIC X(16).
           05  ROUR-FILLER          PIC X(28).
