      * ==================================================================
      * COPYBOOK : CLAF0231 - AMER FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF0231.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(12).
           05  CLAF-INSURED-NAME          PIC X(60).
           05  CLAF-QUANTITY              PIC S9(9) COMP.
           05  CLAF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAF-UPDATED-TS            PIC X(26).
           05  CLAF-CREATED-BY            PIC X(12).
           05  CLAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-APPROVED-FLAG         PIC X.
           05  CLAF-CARGO-CLASS           PIC X(4).
           05  CLAF-PORT-OF-LOADING       PIC X(5).
           05  CLAF-CURRENCY-CODE         PIC X(3).
           05  CLAF-FILLER          PIC X(29).
