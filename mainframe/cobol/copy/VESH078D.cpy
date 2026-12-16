      * ==================================================================
      * COPYBOOK : VESH078D - IBERIA1HULL VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESH078D.
           05  VESH-REC-TYPE        PIC X(2).
           05  VESH-VESSEL-NO             PIC X(12).
           05  VESH-HULL-REF              PIC X(12).
           05  VESH-EXPIRY-DATE           PIC 9(8).
           05  VESH-EXPIRY-DATE-R REDEFINES VESH-EXPIRY-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESH-CURRENCY-CODE         PIC X(3).
           05  VESH-SETTLEMENT-DATE       PIC 9(8).
           05  VESH-SETTLEMENT-DATE-R REDEFINES VESH-SETTLEMENT-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-BROKER-REF            PIC X(14).
           05  VESH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESH-EFFECTIVE-DATE        PIC 9(8).
           05  VESH-EFFECTIVE-DATE-R REDEFINES VESH-EFFECTIVE-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESH-FILLER          PIC X(29).
