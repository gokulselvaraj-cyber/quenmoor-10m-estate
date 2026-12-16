      * ==================================================================
      * COPYBOOK : CERM07DN - IBERIA1MARINE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERM07DN.
           05  CERM-REC-TYPE        PIC X(2).
           05  CERM-CERTIFICATE-NO        PIC X(12).
           05  CERM-MARINE-REF            PIC X(10).
           05  CERM-PERIL-CODE            PIC X(4).
           05  CERM-CREATED-BY            PIC X(12).
           05  CERM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERM-UPDATED-TS            PIC X(26).
           05  CERM-CREATED-TS            PIC X(26).
           05  CERM-COUNTRY-CODE          PIC X(2).
           05  CERM-CANCELLED-FLAG        PIC X.
           05  CERM-SURVEYOR-REF          PIC X(12).
           05  CERM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERM-FILLER          PIC X(27).
