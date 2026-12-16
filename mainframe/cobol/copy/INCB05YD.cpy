      * ==================================================================
      * COPYBOOK : INCB05YD - APAC1BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB05YD.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(10).
           05  INCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCB-CURRENCY-CODE         PIC X(3).
           05  INCB-LINE-COUNT            PIC S9(9) COMP.
           05  INCB-VOYAGE-REF            PIC X(16).
           05  INCB-CREATED-BY            PIC X(12).
           05  INCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCB-FILLER          PIC X(29).
