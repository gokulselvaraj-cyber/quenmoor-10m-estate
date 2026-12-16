      * ==================================================================
      * COPYBOOK : EXCH06M3 - AMER1HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH06M3.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(10).
           05  EXCH-LIEN-FLAG             PIC X.
           05  EXCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCH-REMARKS               PIC X(120).
           05  EXCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCH-BROKER-REF            PIC X(14).
           05  EXCH-LINE-COUNT            PIC S9(9) COMP.
           05  EXCH-SETTLEMENT-DATE       PIC 9(8).
           05  EXCH-SETTLEMENT-DATE-R REDEFINES EXCH-SETTLEMENT-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-INSURED-NAME          PIC X(60).
           05  EXCH-PERIL-CODE            PIC X(4).
           05  EXCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(19).
