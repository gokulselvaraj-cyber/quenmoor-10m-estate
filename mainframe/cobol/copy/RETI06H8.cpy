      * ==================================================================
      * COPYBOOK : RETI06H8 - AMER1INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI06H8.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(10).
           05  RETI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETI-SETTLEMENT-DATE       PIC 9(8).
           05  RETI-SETTLEMENT-DATE-R REDEFINES RETI-SETTLEMENT-DATE.
               10  RETI-YYYY  PIC 9(4).
               10  RETI-MM    PIC 99.
               10  RETI-DD    PIC 99.
           05  RETI-QUANTITY              PIC S9(9) COMP.
           05  RETI-PRIORITY              PIC S9(9) COMP.
           05  RETI-PORT-OF-LOADING       PIC X(5).
           05  RETI-LINE-COUNT            PIC S9(9) COMP.
           05  RETI-COUNTRY-CODE          PIC X(2).
           05  RETI-UPDATED-TS            PIC X(26).
           05  RETI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETI-VOYAGE-REF            PIC X(16).
           05  RETI-FILLER          PIC X(36).
