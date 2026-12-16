      * ==================================================================
      * COPYBOOK : SALM07GX - IBERIA1MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM07GX.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(12).
           05  SALM-CURRENCY-CODE         PIC X(3).
           05  SALM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALM-QUANTITY              PIC S9(9) COMP.
           05  SALM-PORT-OF-LOADING       PIC X(5).
           05  SALM-CREATED-BY            PIC X(12).
           05  SALM-SURVEYOR-REF          PIC X(12).
           05  SALM-FILLER          PIC X(25).
