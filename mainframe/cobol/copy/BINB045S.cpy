      * ==================================================================
      * COPYBOOK : BINB045S - BALTIC BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB045S.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(10).
           05  BINB-PORT-OF-DISCHARGE     PIC X(5).
           05  BINB-REMARKS               PIC X(120).
           05  BINB-CANCELLED-FLAG        PIC X.
           05  BINB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINB-PERIL-CODE            PIC X(4).
           05  BINB-LINE-COUNT            PIC S9(9) COMP.
           05  BINB-STATUS-CODE           PIC X(3).
           05  BINB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINB-UPDATED-TS            PIC X(26).
           05  BINB-FILLER          PIC X(32).
