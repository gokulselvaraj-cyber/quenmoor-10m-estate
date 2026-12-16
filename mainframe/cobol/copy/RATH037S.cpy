      * ==================================================================
      * COPYBOOK : RATH037S - IBERIA HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH037S.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(10).
           05  RATH-PERIL-CODE            PIC X(4).
           05  RATH-SURVEYOR-REF          PIC X(12).
           05  RATH-INSURED-NAME          PIC X(60).
           05  RATH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATH-PRIORITY              PIC S9(9) COMP.
           05  RATH-CURRENCY-CODE         PIC X(3).
           05  RATH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATH-APPROVED-FLAG         PIC X.
           05  RATH-UPDATED-TS            PIC X(26).
           05  RATH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATH-CANCELLED-FLAG        PIC X.
           05  RATH-FILLER          PIC X(32).
