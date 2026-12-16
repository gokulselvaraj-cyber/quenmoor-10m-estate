      * ==================================================================
      * COPYBOOK : LEDM07UD - GULF1MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM07UD.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(10).
           05  LEDM-BROKER-REF            PIC X(14).
           05  LEDM-REMARKS               PIC X(120).
           05  LEDM-APPROVED-FLAG         PIC X.
           05  LEDM-CONTACT-EMAIL         PIC X(80).
           05  LEDM-LINE-COUNT            PIC S9(9) COMP.
           05  LEDM-CREATED-TS            PIC X(26).
           05  LEDM-PORT-OF-LOADING       PIC X(5).
           05  LEDM-FILLER          PIC X(29).
