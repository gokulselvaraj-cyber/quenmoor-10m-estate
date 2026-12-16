      * ==================================================================
      * COPYBOOK : ADJC039Q - IBERIA CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC039Q.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(12).
           05  ADJC-INSURED-NAME          PIC X(60).
           05  ADJC-CARGO-CLASS           PIC X(4).
           05  ADJC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJC-BROKER-REF            PIC X(14).
           05  ADJC-REMARKS               PIC X(120).
           05  ADJC-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJC-CREATED-TS            PIC X(26).
           05  ADJC-SETTLEMENT-DATE       PIC 9(8).
           05  ADJC-SETTLEMENT-DATE-R REDEFINES ADJC-SETTLEMENT-DATE.
               10  ADJC-YYYY  PIC 9(4).
               10  ADJC-MM    PIC 99.
               10  ADJC-DD    PIC 99.
           05  ADJC-VOYAGE-REF            PIC X(16).
           05  ADJC-FILLER          PIC X(30).
