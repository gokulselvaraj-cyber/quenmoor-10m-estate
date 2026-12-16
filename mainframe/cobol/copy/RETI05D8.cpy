      * ==================================================================
      * COPYBOOK : RETI05D8 - EMEA1INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI05D8.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(10).
           05  RETI-CREATED-TS            PIC X(26).
           05  RETI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETI-QUANTITY              PIC S9(9) COMP.
           05  RETI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETI-SURVEYOR-REF          PIC X(12).
           05  RETI-INSURED-NAME          PIC X(60).
           05  RETI-FILLER          PIC X(36).
