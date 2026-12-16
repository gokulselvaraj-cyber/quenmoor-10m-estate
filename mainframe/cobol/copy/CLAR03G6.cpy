      * ==================================================================
      * COPYBOOK : CLAR03G6 - GULF REINSURANCE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR03G6.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAUSE-NO             PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(10).
           05  CLAR-CREATED-BY            PIC X(12).
           05  CLAR-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAR-QUANTITY              PIC S9(9) COMP.
           05  CLAR-PERIL-CODE            PIC X(4).
           05  CLAR-LINE-COUNT            PIC S9(9) COMP.
           05  CLAR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAR-REMARKS               PIC X(120).
           05  CLAR-FILLER          PIC X(22).
