      * ==================================================================
      * COPYBOOK : CONT04T0 - LEVANT TRANSIT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT04T0.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONDITION-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(10).
           05  CONT-CURRENCY-CODE         PIC X(3).
           05  CONT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONT-APPROVED-FLAG         PIC X.
           05  CONT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONT-STATUS-CODE           PIC X(3).
           05  CONT-COUNTRY-CODE          PIC X(2).
           05  CONT-PERIL-CODE            PIC X(4).
           05  CONT-REMARKS               PIC X(120).
           05  CONT-CREATED-TS            PIC X(26).
           05  CONT-FILLER          PIC X(28).
