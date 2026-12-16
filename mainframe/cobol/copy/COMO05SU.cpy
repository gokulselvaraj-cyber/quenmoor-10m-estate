      * ==================================================================
      * COPYBOOK : COMO05SU - APAC1OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO05SU.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(10).
           05  COMO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMO-BROKER-REF            PIC X(14).
           05  COMO-CURRENCY-CODE         PIC X(3).
           05  COMO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMO-QUANTITY              PIC S9(9) COMP.
           05  COMO-PORT-OF-DISCHARGE     PIC X(5).
           05  COMO-UPDATED-TS            PIC X(26).
           05  COMO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMO-CANCELLED-FLAG        PIC X.
           05  COMO-LINE-COUNT            PIC S9(9) COMP.
           05  COMO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMO-SETTLEMENT-DATE       PIC 9(8).
           05  COMO-SETTLEMENT-DATE-R REDEFINES COMO-SETTLEMENT-DATE.
               10  COMO-YYYY  PIC 9(4).
               10  COMO-MM    PIC 99.
               10  COMO-DD    PIC 99.
           05  COMO-FILLER          PIC X(22).
