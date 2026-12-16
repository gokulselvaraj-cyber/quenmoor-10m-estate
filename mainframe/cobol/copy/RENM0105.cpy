      * ==================================================================
      * COPYBOOK : RENM0105 - EMEA MARINE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENM0105.
           05  RENM-REC-TYPE        PIC X(2).
           05  RENM-RENEWAL-NO            PIC X(12).
           05  RENM-MARINE-REF            PIC X(16).
           05  RENM-PRIORITY              PIC S9(9) COMP.
           05  RENM-UPDATED-TS            PIC X(26).
           05  RENM-SETTLEMENT-DATE       PIC 9(8).
           05  RENM-SETTLEMENT-DATE-R REDEFINES RENM-SETTLEMENT-DATE.
               10  RENM-YYYY  PIC 9(4).
               10  RENM-MM    PIC 99.
               10  RENM-DD    PIC 99.
           05  RENM-LINE-COUNT            PIC S9(9) COMP.
           05  RENM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENM-TREATY-REF            PIC X(12).
           05  RENM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENM-PORT-OF-DISCHARGE     PIC X(5).
           05  RENM-SURVEYOR-REF          PIC X(12).
           05  RENM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENM-FILLER          PIC X(21).
