      * ==================================================================
      * COPYBOOK : SETT05RR - APAC1TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT05RR.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(12).
           05  SETT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETT-PORT-OF-DISCHARGE     PIC X(5).
           05  SETT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETT-QUANTITY              PIC S9(9) COMP.
           05  SETT-LIEN-FLAG             PIC X.
           05  SETT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETT-FILLER          PIC X(31).
