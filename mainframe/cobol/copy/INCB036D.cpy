      * ==================================================================
      * COPYBOOK : INCB036D - IBERIA BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB036D.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(16).
           05  INCB-EXPIRY-DATE           PIC 9(8).
           05  INCB-EXPIRY-DATE-R REDEFINES INCB-EXPIRY-DATE.
               10  INCB-YYYY  PIC 9(4).
               10  INCB-MM    PIC 99.
               10  INCB-DD    PIC 99.
           05  INCB-PERIL-CODE            PIC X(4).
           05  INCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCB-SURVEYOR-REF          PIC X(12).
           05  INCB-CONTACT-EMAIL         PIC X(80).
           05  INCB-VOYAGE-REF            PIC X(16).
           05  INCB-CANCELLED-FLAG        PIC X.
           05  INCB-PORT-OF-DISCHARGE     PIC X(5).
           05  INCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCB-SETTLEMENT-DATE       PIC 9(8).
           05  INCB-SETTLEMENT-DATE-R REDEFINES INCB-SETTLEMENT-DATE.
               10  INCB-YYYY  PIC 9(4).
               10  INCB-MM    PIC 99.
               10  INCB-DD    PIC 99.
           05  INCB-STATUS-CODE           PIC X(3).
           05  INCB-FILLER          PIC X(29).
