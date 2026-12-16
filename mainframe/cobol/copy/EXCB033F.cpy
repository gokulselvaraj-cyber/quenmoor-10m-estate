      * ==================================================================
      * COPYBOOK : EXCB033F - IBERIA BROKER EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB033F.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCESS-NO             PIC X(12).
           05  EXCB-BROKER-REF            PIC X(10).
           05  EXCB-REMARKS               PIC X(120).
           05  EXCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCB-PORT-OF-LOADING       PIC X(5).
           05  EXCB-APPROVED-FLAG         PIC X.
           05  EXCB-VESSEL-NAME           PIC X(40).
           05  EXCB-SETTLEMENT-DATE       PIC 9(8).
           05  EXCB-SETTLEMENT-DATE-R REDEFINES EXCB-SETTLEMENT-DATE.
               10  EXCB-YYYY  PIC 9(4).
               10  EXCB-MM    PIC 99.
               10  EXCB-DD    PIC 99.
           05  EXCB-PERIL-CODE            PIC X(4).
           05  EXCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-EFFECTIVE-DATE        PIC 9(8).
           05  EXCB-EFFECTIVE-DATE-R REDEFINES EXCB-EFFECTIVE-DATE.
               10  EXCB-YYYY  PIC 9(4).
               10  EXCB-MM    PIC 99.
               10  EXCB-DD    PIC 99.
           05  EXCB-FILLER          PIC X(19).
