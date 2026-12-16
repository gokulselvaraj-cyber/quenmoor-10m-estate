      * ==================================================================
      * COPYBOOK : CESB03GV - GULF BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB03GV.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(10).
           05  CESB-QUANTITY              PIC S9(9) COMP.
           05  CESB-PORT-OF-DISCHARGE     PIC X(5).
           05  CESB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESB-PERIL-CODE            PIC X(4).
           05  CESB-COUNTRY-CODE          PIC X(2).
           05  CESB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESB-LINE-COUNT            PIC S9(9) COMP.
           05  CESB-EXPIRY-DATE           PIC 9(8).
           05  CESB-EXPIRY-DATE-R REDEFINES CESB-EXPIRY-DATE.
               10  CESB-YYYY  PIC 9(4).
               10  CESB-MM    PIC 99.
               10  CESB-DD    PIC 99.
           05  CESB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESB-CREATED-TS            PIC X(26).
           05  CESB-INSURED-NAME          PIC X(60).
           05  CESB-FILLER          PIC X(23).
