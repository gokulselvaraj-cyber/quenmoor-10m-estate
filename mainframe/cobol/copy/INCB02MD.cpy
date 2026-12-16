      * ==================================================================
      * COPYBOOK : INCB02MD - NORDIC BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB02MD.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(10).
           05  INCB-SURVEYOR-REF          PIC X(12).
           05  INCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCB-QUANTITY              PIC S9(9) COMP.
           05  INCB-CONTACT-EMAIL         PIC X(80).
           05  INCB-UPDATED-TS            PIC X(26).
           05  INCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCB-FILLER          PIC X(29).
