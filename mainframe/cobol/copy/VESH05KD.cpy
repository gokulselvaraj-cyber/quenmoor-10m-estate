      * ==================================================================
      * COPYBOOK : VESH05KD - APAC1HULL VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESH05KD.
           05  VESH-REC-TYPE        PIC X(2).
           05  VESH-VESSEL-NO             PIC X(12).
           05  VESH-HULL-REF              PIC X(10).
           05  VESH-CURRENCY-CODE         PIC X(3).
           05  VESH-EFFECTIVE-DATE        PIC 9(8).
           05  VESH-EFFECTIVE-DATE-R REDEFINES VESH-EFFECTIVE-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-EXPIRY-DATE           PIC 9(8).
           05  VESH-EXPIRY-DATE-R REDEFINES VESH-EXPIRY-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-QUANTITY              PIC S9(9) COMP.
           05  VESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESH-LINE-COUNT            PIC S9(9) COMP.
           05  VESH-CARGO-CLASS           PIC X(4).
           05  VESH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESH-COUNTRY-CODE          PIC X(2).
           05  VESH-CANCELLED-FLAG        PIC X.
           05  VESH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESH-SETTLEMENT-DATE       PIC 9(8).
           05  VESH-SETTLEMENT-DATE-R REDEFINES VESH-SETTLEMENT-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-FILLER          PIC X(29).
