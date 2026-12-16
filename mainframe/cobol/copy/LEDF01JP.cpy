      * ==================================================================
      * COPYBOOK : LEDF01JP - APAC FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF01JP.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(12).
           05  LEDF-APPROVED-FLAG         PIC X.
           05  LEDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDF-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDF-COUNTRY-CODE          PIC X(2).
           05  LEDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDF-BROKER-REF            PIC X(14).
           05  LEDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDF-SETTLEMENT-DATE       PIC 9(8).
           05  LEDF-SETTLEMENT-DATE-R REDEFINES LEDF-SETTLEMENT-DATE.
               10  LEDF-YYYY  PIC 9(4).
               10  LEDF-MM    PIC 99.
               10  LEDF-DD    PIC 99.
           05  LEDF-CONTACT-EMAIL         PIC X(80).
           05  LEDF-FILLER          PIC X(29).
