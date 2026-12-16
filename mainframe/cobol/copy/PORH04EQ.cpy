      * ==================================================================
      * COPYBOOK : PORH04EQ - BALTIC HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH04EQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(10).
           05  PORH-SETTLEMENT-DATE       PIC 9(8).
           05  PORH-SETTLEMENT-DATE-R REDEFINES PORH-SETTLEMENT-DATE.
               10  PORH-YYYY  PIC 9(4).
               10  PORH-MM    PIC 99.
               10  PORH-DD    PIC 99.
           05  PORH-CREATED-TS            PIC X(26).
           05  PORH-CREATED-BY            PIC X(12).
           05  PORH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORH-CANCELLED-FLAG        PIC X.
           05  PORH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORH-REMARKS               PIC X(120).
           05  PORH-CONTACT-EMAIL         PIC X(80).
           05  PORH-QUANTITY              PIC S9(9) COMP.
           05  PORH-FILLER          PIC X(18).
