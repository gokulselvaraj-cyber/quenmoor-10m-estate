      * ==================================================================
      * COPYBOOK : STAF07B9 - IBERIA1FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF07B9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(10).
           05  STAF-CURRENCY-CODE         PIC X(3).
           05  STAF-TREATY-REF            PIC X(12).
           05  STAF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAF-PRIORITY              PIC S9(9) COMP.
           05  STAF-PORT-OF-DISCHARGE     PIC X(5).
           05  STAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAF-QUANTITY              PIC S9(9) COMP.
           05  STAF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAF-INSURED-NAME          PIC X(60).
           05  STAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAF-BROKER-REF            PIC X(14).
           05  STAF-FILLER          PIC X(37).
