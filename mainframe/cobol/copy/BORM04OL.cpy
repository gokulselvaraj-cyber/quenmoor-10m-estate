      * ==================================================================
      * COPYBOOK : BORM04OL - LEVANT MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM04OL.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(10).
           05  BORM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORM-CREATED-TS            PIC X(26).
           05  BORM-CONTACT-EMAIL         PIC X(80).
           05  BORM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORM-STATUS-CODE           PIC X(3).
           05  BORM-CREATED-BY            PIC X(12).
           05  BORM-PERIL-CODE            PIC X(4).
           05  BORM-CURRENCY-CODE         PIC X(3).
           05  BORM-FILLER          PIC X(37).
