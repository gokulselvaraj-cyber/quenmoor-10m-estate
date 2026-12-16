      * ==================================================================
      * COPYBOOK : SALL087L - GULF1LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL087L.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(16).
           05  SALL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALL-SURVEYOR-REF          PIC X(12).
           05  SALL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALL-CREATED-TS            PIC X(26).
           05  SALL-SETTLEMENT-DATE       PIC 9(8).
           05  SALL-SETTLEMENT-DATE-R REDEFINES SALL-SETTLEMENT-DATE.
               10  SALL-YYYY  PIC 9(4).
               10  SALL-MM    PIC 99.
               10  SALL-DD    PIC 99.
           05  SALL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALL-PORT-OF-DISCHARGE     PIC X(5).
           05  SALL-CONTACT-EMAIL         PIC X(80).
           05  SALL-BROKER-REF            PIC X(14).
           05  SALL-LINE-COUNT            PIC S9(9) COMP.
           05  SALL-UPDATED-TS            PIC X(26).
           05  SALL-FILLER          PIC X(25).
