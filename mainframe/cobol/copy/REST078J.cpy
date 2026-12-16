      * ==================================================================
      * COPYBOOK : REST078J - IBERIA1TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST078J.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(10).
           05  REST-CREATED-BY            PIC X(12).
           05  REST-SETTLEMENT-DATE       PIC 9(8).
           05  REST-SETTLEMENT-DATE-R REDEFINES REST-SETTLEMENT-DATE.
               10  REST-YYYY  PIC 9(4).
               10  REST-MM    PIC 99.
               10  REST-DD    PIC 99.
           05  REST-QUANTITY              PIC S9(9) COMP.
           05  REST-EFFECTIVE-DATE        PIC 9(8).
           05  REST-EFFECTIVE-DATE-R REDEFINES REST-EFFECTIVE-DATE.
               10  REST-YYYY  PIC 9(4).
               10  REST-MM    PIC 99.
               10  REST-DD    PIC 99.
           05  REST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REST-TREATY-REF            PIC X(12).
           05  REST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REST-BROKER-REF            PIC X(14).
           05  REST-UPDATED-TS            PIC X(26).
           05  REST-VOYAGE-REF            PIC X(16).
           05  REST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REST-FILLER          PIC X(35).
