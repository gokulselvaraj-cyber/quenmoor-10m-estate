      * ==================================================================
      * COPYBOOK : PORP02XE - IBERIA PROJECT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORP02XE.
           05  PORP-REC-TYPE        PIC X(2).
           05  PORP-PORT-NO               PIC X(12).
           05  PORP-PROJECT-REF           PIC X(12).
           05  PORP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORP-QUANTITY              PIC S9(9) COMP.
           05  PORP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORP-BROKER-REF            PIC X(14).
           05  PORP-PORT-OF-LOADING       PIC X(5).
           05  PORP-UPDATED-TS            PIC X(26).
           05  PORP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORP-PERIL-CODE            PIC X(4).
           05  PORP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORP-PRIORITY              PIC S9(9) COMP.
           05  PORP-FILLER          PIC X(18).
