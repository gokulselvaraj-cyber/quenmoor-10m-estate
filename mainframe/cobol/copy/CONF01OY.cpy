      * ==================================================================
      * COPYBOOK : CONF01OY - AMER FLEET CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF01OY.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONTAINER-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONF-CURRENCY-CODE         PIC X(3).
           05  CONF-CARGO-CLASS           PIC X(4).
           05  CONF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONF-INSURED-NAME          PIC X(60).
           05  CONF-STATUS-CODE           PIC X(3).
           05  CONF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONF-FILLER          PIC X(26).
