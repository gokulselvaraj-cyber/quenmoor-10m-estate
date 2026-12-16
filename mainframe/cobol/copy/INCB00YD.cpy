      * ==================================================================
      * COPYBOOK : INCB00YD - EMEA BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB00YD.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(10).
           05  INCB-VESSEL-NAME           PIC X(40).
           05  INCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCB-INSURED-NAME          PIC X(60).
           05  INCB-QUANTITY              PIC S9(9) COMP.
           05  INCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCB-PERIL-CODE            PIC X(4).
           05  INCB-CREATED-BY            PIC X(12).
           05  INCB-LINE-COUNT            PIC S9(9) COMP.
           05  INCB-REMARKS               PIC X(120).
           05  INCB-FILLER          PIC X(29).
