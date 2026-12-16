      * ==================================================================
      * COPYBOOK : LEDM052D - EMEA1MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM052D.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(16).
           05  LEDM-PORT-OF-LOADING       PIC X(5).
           05  LEDM-COUNTRY-CODE          PIC X(2).
           05  LEDM-SETTLEMENT-DATE       PIC 9(8).
           05  LEDM-SETTLEMENT-DATE-R REDEFINES LEDM-SETTLEMENT-DATE.
               10  LEDM-YYYY  PIC 9(4).
               10  LEDM-MM    PIC 99.
               10  LEDM-DD    PIC 99.
           05  LEDM-APPROVED-FLAG         PIC X.
           05  LEDM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDM-LIEN-FLAG             PIC X.
           05  LEDM-REMARKS               PIC X(120).
           05  LEDM-INSURED-NAME          PIC X(60).
           05  LEDM-BROKER-REF            PIC X(14).
           05  LEDM-VESSEL-NAME           PIC X(40).
           05  LEDM-PRIORITY              PIC S9(9) COMP.
           05  LEDM-FILLER          PIC X(29).
