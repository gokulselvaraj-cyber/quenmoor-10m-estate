      * ==================================================================
      * COPYBOOK : CARL089K - GULF1LIABILITY CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARL089K.
           05  CARL-REC-TYPE        PIC X(2).
           05  CARL-CARRIER-NO            PIC X(12).
           05  CARL-LIABILITY-REF         PIC X(12).
           05  CARL-INSURED-NAME          PIC X(60).
           05  CARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARL-CURRENCY-CODE         PIC X(3).
           05  CARL-UPDATED-TS            PIC X(26).
           05  CARL-SETTLEMENT-DATE       PIC 9(8).
           05  CARL-SETTLEMENT-DATE-R REDEFINES CARL-SETTLEMENT-DATE.
               10  CARL-YYYY  PIC 9(4).
               10  CARL-MM    PIC 99.
               10  CARL-DD    PIC 99.
           05  CARL-BROKER-REF            PIC X(14).
           05  CARL-CONTACT-EMAIL         PIC X(80).
           05  CARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARL-LINE-COUNT            PIC S9(9) COMP.
           05  CARL-CARGO-CLASS           PIC X(4).
           05  CARL-CANCELLED-FLAG        PIC X.
           05  CARL-PORT-OF-DISCHARGE     PIC X(5).
           05  CARL-FILLER          PIC X(24).
