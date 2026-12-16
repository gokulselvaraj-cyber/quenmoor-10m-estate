      * ==================================================================
      * COPYBOOK : WARB05HZ - EMEA1BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB05HZ.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(16).
           05  WARB-SETTLEMENT-DATE       PIC 9(8).
           05  WARB-SETTLEMENT-DATE-R REDEFINES WARB-SETTLEMENT-DATE.
               10  WARB-YYYY  PIC 9(4).
               10  WARB-MM    PIC 99.
               10  WARB-DD    PIC 99.
           05  WARB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARB-PERIL-CODE            PIC X(4).
           05  WARB-SURVEYOR-REF          PIC X(12).
           05  WARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARB-LINE-COUNT            PIC S9(9) COMP.
           05  WARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARB-VESSEL-NAME           PIC X(40).
           05  WARB-FILLER          PIC X(39).
