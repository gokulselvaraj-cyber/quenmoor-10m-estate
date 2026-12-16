      * ==================================================================
      * COPYBOOK : BINO03P4 - GULF OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO03P4.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(10).
           05  BINO-CURRENCY-CODE         PIC X(3).
           05  BINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINO-BROKER-REF            PIC X(14).
           05  BINO-SURVEYOR-REF          PIC X(12).
           05  BINO-STATUS-CODE           PIC X(3).
           05  BINO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINO-SETTLEMENT-DATE       PIC 9(8).
           05  BINO-SETTLEMENT-DATE-R REDEFINES BINO-SETTLEMENT-DATE.
               10  BINO-YYYY  PIC 9(4).
               10  BINO-MM    PIC 99.
               10  BINO-DD    PIC 99.
           05  BINO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINO-TREATY-REF            PIC X(12).
           05  BINO-COUNTRY-CODE          PIC X(2).
           05  BINO-LINE-COUNT            PIC S9(9) COMP.
           05  BINO-FILLER          PIC X(32).
