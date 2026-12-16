      * ==================================================================
      * COPYBOOK : CLAF06J1 - AMER1FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF06J1.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(16).
           05  CLAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-REMARKS               PIC X(120).
           05  CLAF-UPDATED-TS            PIC X(26).
           05  CLAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAF-STATUS-CODE           PIC X(3).
           05  CLAF-APPROVED-FLAG         PIC X.
           05  CLAF-CURRENCY-CODE         PIC X(3).
           05  CLAF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAF-PERIL-CODE            PIC X(4).
           05  CLAF-CREATED-TS            PIC X(26).
           05  CLAF-FILLER          PIC X(29).
