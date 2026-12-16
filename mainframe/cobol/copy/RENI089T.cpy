      * ==================================================================
      * COPYBOOK : RENI089T - GULF1INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI089T.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(12).
           05  RENI-VOYAGE-REF            PIC X(16).
           05  RENI-CURRENCY-CODE         PIC X(3).
           05  RENI-VESSEL-NAME           PIC X(40).
           05  RENI-SETTLEMENT-DATE       PIC 9(8).
           05  RENI-SETTLEMENT-DATE-R REDEFINES RENI-SETTLEMENT-DATE.
               10  RENI-YYYY  PIC 9(4).
               10  RENI-MM    PIC 99.
               10  RENI-DD    PIC 99.
           05  RENI-REMARKS               PIC X(120).
           05  RENI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENI-STATUS-CODE           PIC X(3).
           05  RENI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENI-FILLER          PIC X(33).
