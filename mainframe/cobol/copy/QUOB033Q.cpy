      * ==================================================================
      * COPYBOOK : QUOB033Q - IBERIA BROKER QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOB033Q.
           05  QUOB-REC-TYPE        PIC X(2).
           05  QUOB-QUOTE-NO              PIC X(12).
           05  QUOB-BROKER-REF            PIC X(10).
           05  QUOB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOB-STATUS-CODE           PIC X(3).
           05  QUOB-LIEN-FLAG             PIC X.
           05  QUOB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOB-COUNTRY-CODE          PIC X(2).
           05  QUOB-PORT-OF-LOADING       PIC X(5).
           05  QUOB-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOB-SETTLEMENT-DATE       PIC 9(8).
           05  QUOB-SETTLEMENT-DATE-R REDEFINES QUOB-SETTLEMENT-DATE.
               10  QUOB-YYYY  PIC 9(4).
               10  QUOB-MM    PIC 99.
               10  QUOB-DD    PIC 99.
           05  QUOB-SURVEYOR-REF          PIC X(12).
           05  QUOB-CONTACT-EMAIL         PIC X(80).
           05  QUOB-FILLER          PIC X(30).
