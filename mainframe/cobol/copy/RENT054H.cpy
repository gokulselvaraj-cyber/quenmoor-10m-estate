      * ==================================================================
      * COPYBOOK : RENT054H - EMEA1TRANSIT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENT054H.
           05  RENT-REC-TYPE        PIC X(2).
           05  RENT-RENEWAL-NO            PIC X(12).
           05  RENT-TRANSIT-REF           PIC X(10).
           05  RENT-REMARKS               PIC X(120).
           05  RENT-QUANTITY              PIC S9(9) COMP.
           05  RENT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENT-LINE-COUNT            PIC S9(9) COMP.
           05  RENT-EXPIRY-DATE           PIC 9(8).
           05  RENT-EXPIRY-DATE-R REDEFINES RENT-EXPIRY-DATE.
               10  RENT-YYYY  PIC 9(4).
               10  RENT-MM    PIC 99.
               10  RENT-DD    PIC 99.
           05  RENT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENT-SETTLEMENT-DATE       PIC 9(8).
           05  RENT-SETTLEMENT-DATE-R REDEFINES RENT-SETTLEMENT-DATE.
               10  RENT-YYYY  PIC 9(4).
               10  RENT-MM    PIC 99.
               10  RENT-DD    PIC 99.
           05  RENT-PORT-OF-DISCHARGE     PIC X(5).
           05  RENT-CANCELLED-FLAG        PIC X.
           05  RENT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENT-FILLER          PIC X(33).
