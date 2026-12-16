      * ==================================================================
      * COPYBOOK : EXCH07Q3 - IBERIA1HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH07Q3.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(12).
           05  EXCH-VESSEL-NAME           PIC X(40).
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-BROKER-REF            PIC X(14).
           05  EXCH-COUNTRY-CODE          PIC X(2).
           05  EXCH-PERIL-CODE            PIC X(4).
           05  EXCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCH-EFFECTIVE-DATE        PIC 9(8).
           05  EXCH-EFFECTIVE-DATE-R REDEFINES EXCH-EFFECTIVE-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCH-REMARKS               PIC X(120).
           05  EXCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(19).
