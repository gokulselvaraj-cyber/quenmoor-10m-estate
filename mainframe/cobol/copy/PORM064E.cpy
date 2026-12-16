      * ==================================================================
      * COPYBOOK : PORM064E - AMER1MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM064E.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(12).
           05  PORM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORM-PERIL-CODE            PIC X(4).
           05  PORM-TREATY-REF            PIC X(12).
           05  PORM-CREATED-BY            PIC X(12).
           05  PORM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORM-COUNTRY-CODE          PIC X(2).
           05  PORM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORM-CANCELLED-FLAG        PIC X.
           05  PORM-LINE-COUNT            PIC S9(9) COMP.
           05  PORM-UPDATED-TS            PIC X(26).
           05  PORM-INSURED-NAME          PIC X(60).
           05  PORM-FILLER          PIC X(30).
