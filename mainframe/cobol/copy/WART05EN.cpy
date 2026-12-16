      * ==================================================================
      * COPYBOOK : WART05EN - EMEA1TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART05EN.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(10).
           05  WART-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WART-INSURED-NAME          PIC X(60).
           05  WART-BROKER-REF            PIC X(14).
           05  WART-REMARKS               PIC X(120).
           05  WART-PRIORITY              PIC S9(9) COMP.
           05  WART-PORT-OF-DISCHARGE     PIC X(5).
           05  WART-UPDATED-TS            PIC X(26).
           05  WART-SETTLEMENT-DATE       PIC 9(8).
           05  WART-SETTLEMENT-DATE-R REDEFINES WART-SETTLEMENT-DATE.
               10  WART-YYYY  PIC 9(4).
               10  WART-MM    PIC 99.
               10  WART-DD    PIC 99.
           05  WART-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WART-LINE-COUNT            PIC S9(9) COMP.
           05  WART-FILLER          PIC X(39).
