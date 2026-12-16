      * ==================================================================
      * COPYBOOK : CONM068O - AMER1MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM068O.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(10).
           05  CONM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-COUNTRY-CODE          PIC X(2).
           05  CONM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONM-CREATED-BY            PIC X(12).
           05  CONM-PRIORITY              PIC S9(9) COMP.
           05  CONM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONM-STATUS-CODE           PIC X(3).
           05  CONM-QUANTITY              PIC S9(9) COMP.
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONM-FILLER          PIC X(16).
