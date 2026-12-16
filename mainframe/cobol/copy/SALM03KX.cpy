      * ==================================================================
      * COPYBOOK : SALM03KX - GULF MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM03KX.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(12).
           05  SALM-VESSEL-NAME           PIC X(40).
           05  SALM-INSURED-NAME          PIC X(60).
           05  SALM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALM-COUNTRY-CODE          PIC X(2).
           05  SALM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALM-PERIL-CODE            PIC X(4).
           05  SALM-PORT-OF-LOADING       PIC X(5).
           05  SALM-FILLER          PIC X(25).
