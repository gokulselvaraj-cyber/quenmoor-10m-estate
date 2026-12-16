      * ==================================================================
      * COPYBOOK : EXCH0263 - AMER HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH0263.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(16).
           05  EXCH-SETTLEMENT-DATE       PIC 9(8).
           05  EXCH-SETTLEMENT-DATE-R REDEFINES EXCH-SETTLEMENT-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-VESSEL-NAME           PIC X(40).
           05  EXCH-PORT-OF-LOADING       PIC X(5).
           05  EXCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-STATUS-CODE           PIC X(3).
           05  EXCH-PERIL-CODE            PIC X(4).
           05  EXCH-QUANTITY              PIC S9(9) COMP.
           05  EXCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(19).
