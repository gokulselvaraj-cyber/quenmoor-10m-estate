      * ==================================================================
      * COPYBOOK : PREB07F5 - IBERIA1BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB07F5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(12).
           05  PREB-LINE-COUNT            PIC S9(9) COMP.
           05  PREB-CREATED-TS            PIC X(26).
           05  PREB-SETTLEMENT-DATE       PIC 9(8).
           05  PREB-SETTLEMENT-DATE-R REDEFINES PREB-SETTLEMENT-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-PORT-OF-DISCHARGE     PIC X(5).
           05  PREB-CURRENCY-CODE         PIC X(3).
           05  PREB-STATUS-CODE           PIC X(3).
           05  PREB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREB-SURVEYOR-REF          PIC X(12).
           05  PREB-UPDATED-TS            PIC X(26).
           05  PREB-FILLER          PIC X(33).
