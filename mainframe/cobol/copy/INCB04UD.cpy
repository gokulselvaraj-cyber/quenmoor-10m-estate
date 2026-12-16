      * ==================================================================
      * COPYBOOK : INCB04UD - LEVANT BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB04UD.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(10).
           05  INCB-PRIORITY              PIC S9(9) COMP.
           05  INCB-QUANTITY              PIC S9(9) COMP.
           05  INCB-PORT-OF-LOADING       PIC X(5).
           05  INCB-PERIL-CODE            PIC X(4).
           05  INCB-SETTLEMENT-DATE       PIC 9(8).
           05  INCB-SETTLEMENT-DATE-R REDEFINES INCB-SETTLEMENT-DATE.
               10  INCB-YYYY  PIC 9(4).
               10  INCB-MM    PIC 99.
               10  INCB-DD    PIC 99.
           05  INCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCB-SURVEYOR-REF          PIC X(12).
           05  INCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCB-FILLER          PIC X(29).
