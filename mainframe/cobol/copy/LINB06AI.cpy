      * ==================================================================
      * COPYBOOK : LINB06AI - AMER1BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB06AI.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(10).
           05  LINB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINB-PERIL-CODE            PIC X(4).
           05  LINB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINB-UPDATED-TS            PIC X(26).
           05  LINB-INSURED-NAME          PIC X(60).
           05  LINB-PORT-OF-DISCHARGE     PIC X(5).
           05  LINB-PRIORITY              PIC S9(9) COMP.
           05  LINB-CREATED-BY            PIC X(12).
           05  LINB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINB-CONTACT-EMAIL         PIC X(80).
           05  LINB-FILLER          PIC X(34).
