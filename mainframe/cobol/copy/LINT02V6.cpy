      * ==================================================================
      * COPYBOOK : LINT02V6 - IBERIA TRANSIT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINT02V6.
           05  LINT-REC-TYPE        PIC X(2).
           05  LINT-LINESLIP-NO           PIC X(12).
           05  LINT-TRANSIT-REF           PIC X(10).
           05  LINT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINT-COUNTRY-CODE          PIC X(2).
           05  LINT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINT-BROKER-REF            PIC X(14).
           05  LINT-QUANTITY              PIC S9(9) COMP.
           05  LINT-PORT-OF-DISCHARGE     PIC X(5).
           05  LINT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINT-PORT-OF-LOADING       PIC X(5).
           05  LINT-CURRENCY-CODE         PIC X(3).
           05  LINT-FILLER          PIC X(34).
