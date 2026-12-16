      * ==================================================================
      * COPYBOOK : ROUB04W0 - LEVANT BROKER ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUB04W0.
           05  ROUB-REC-TYPE        PIC X(2).
           05  ROUB-ROUTE-NO              PIC X(12).
           05  ROUB-BROKER-REF            PIC X(10).
           05  ROUB-REMARKS               PIC X(120).
           05  ROUB-TREATY-REF            PIC X(12).
           05  ROUB-CREATED-TS            PIC X(26).
           05  ROUB-PERIL-CODE            PIC X(4).
           05  ROUB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUB-APPROVED-FLAG         PIC X.
           05  ROUB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUB-SURVEYOR-REF          PIC X(12).
           05  ROUB-VESSEL-NAME           PIC X(40).
           05  ROUB-CURRENCY-CODE         PIC X(3).
           05  ROUB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUB-FILLER          PIC X(16).
