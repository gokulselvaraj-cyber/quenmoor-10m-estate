      * ==================================================================
      * COPYBOOK : LINB06UI - NORDIC1BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB06UI.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(10).
           05  LINB-VESSEL-NAME           PIC X(40).
           05  LINB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINB-COUNTRY-CODE          PIC X(2).
           05  LINB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINB-LINE-COUNT            PIC S9(9) COMP.
           05  LINB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINB-PORT-OF-LOADING       PIC X(5).
           05  LINB-QUANTITY              PIC S9(9) COMP.
           05  LINB-CREATED-TS            PIC X(26).
           05  LINB-CREATED-BY            PIC X(12).
           05  LINB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINB-FILLER          PIC X(34).
