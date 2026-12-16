      * ==================================================================
      * COPYBOOK : PORI06Q2 - NORDIC1INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI06Q2.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(10).
           05  PORI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORI-PORT-OF-DISCHARGE     PIC X(5).
           05  PORI-EXPIRY-DATE           PIC 9(8).
           05  PORI-EXPIRY-DATE-R REDEFINES PORI-EXPIRY-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-CREATED-BY            PIC X(12).
           05  PORI-BROKER-REF            PIC X(14).
           05  PORI-SETTLEMENT-DATE       PIC 9(8).
           05  PORI-SETTLEMENT-DATE-R REDEFINES PORI-SETTLEMENT-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-VESSEL-NAME           PIC X(40).
           05  PORI-VOYAGE-REF            PIC X(16).
           05  PORI-LINE-COUNT            PIC S9(9) COMP.
           05  PORI-EFFECTIVE-DATE        PIC 9(8).
           05  PORI-EFFECTIVE-DATE-R REDEFINES PORI-EFFECTIVE-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-FILLER          PIC X(18).
