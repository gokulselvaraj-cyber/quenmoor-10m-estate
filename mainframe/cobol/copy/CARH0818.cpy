      * ==================================================================
      * COPYBOOK : CARH0818 - GULF1HULL CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARH0818.
           05  CARH-REC-TYPE        PIC X(2).
           05  CARH-CARRIER-NO            PIC X(12).
           05  CARH-HULL-REF              PIC X(16).
           05  CARH-PRIORITY              PIC S9(9) COMP.
           05  CARH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARH-EFFECTIVE-DATE        PIC 9(8).
           05  CARH-EFFECTIVE-DATE-R REDEFINES CARH-EFFECTIVE-DATE.
               10  CARH-YYYY  PIC 9(4).
               10  CARH-MM    PIC 99.
               10  CARH-DD    PIC 99.
           05  CARH-VESSEL-NAME           PIC X(40).
           05  CARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARH-CANCELLED-FLAG        PIC X.
           05  CARH-STATUS-CODE           PIC X(3).
           05  CARH-LINE-COUNT            PIC S9(9) COMP.
           05  CARH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARH-CREATED-TS            PIC X(26).
           05  CARH-INSURED-NAME          PIC X(60).
           05  CARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARH-FILLER          PIC X(36).
