      * ==================================================================
      * COPYBOOK : SETM06NF - AMER1MARINE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETM06NF.
           05  SETM-REC-TYPE        PIC X(2).
           05  SETM-SETTLEMENT-NO         PIC X(12).
           05  SETM-MARINE-REF            PIC X(12).
           05  SETM-CARGO-CLASS           PIC X(4).
           05  SETM-LINE-COUNT            PIC S9(9) COMP.
           05  SETM-COUNTRY-CODE          PIC X(2).
           05  SETM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETM-LIEN-FLAG             PIC X.
           05  SETM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETM-QUANTITY              PIC S9(9) COMP.
           05  SETM-PORT-OF-DISCHARGE     PIC X(5).
           05  SETM-CURRENCY-CODE         PIC X(3).
           05  SETM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETM-FILLER          PIC X(19).
