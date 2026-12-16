      * ==================================================================
      * COPYBOOK : RESM0707 - NORDIC1MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM0707.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(12).
           05  RESM-SETTLEMENT-DATE       PIC 9(8).
           05  RESM-SETTLEMENT-DATE-R REDEFINES RESM-SETTLEMENT-DATE.
               10  RESM-YYYY  PIC 9(4).
               10  RESM-MM    PIC 99.
               10  RESM-DD    PIC 99.
           05  RESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESM-BROKER-REF            PIC X(14).
           05  RESM-CURRENCY-CODE         PIC X(3).
           05  RESM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESM-UPDATED-TS            PIC X(26).
           05  RESM-INSURED-NAME          PIC X(60).
           05  RESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESM-APPROVED-FLAG         PIC X.
           05  RESM-VOYAGE-REF            PIC X(16).
           05  RESM-PRIORITY              PIC S9(9) COMP.
           05  RESM-FILLER          PIC X(23).
