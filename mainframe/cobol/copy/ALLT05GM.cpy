      * ==================================================================
      * COPYBOOK : ALLT05GM - EMEA1TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT05GM.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(12).
           05  ALLT-CARGO-CLASS           PIC X(4).
           05  ALLT-STATUS-CODE           PIC X(3).
           05  ALLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLT-UPDATED-TS            PIC X(26).
           05  ALLT-VOYAGE-REF            PIC X(16).
           05  ALLT-PRIORITY              PIC S9(9) COMP.
           05  ALLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLT-FILLER          PIC X(38).
