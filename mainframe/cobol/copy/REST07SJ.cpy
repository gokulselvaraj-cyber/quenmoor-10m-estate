      * ==================================================================
      * COPYBOOK : REST07SJ - GULF1TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST07SJ.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(12).
           05  REST-QUANTITY              PIC S9(9) COMP.
           05  REST-PORT-OF-LOADING       PIC X(5).
           05  REST-PERIL-CODE            PIC X(4).
           05  REST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REST-VOYAGE-REF            PIC X(16).
           05  REST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REST-FILLER          PIC X(35).
