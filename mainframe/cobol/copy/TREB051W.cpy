      * ==================================================================
      * COPYBOOK : TREB051W - EMEA1BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB051W.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(10).
           05  TREB-UPDATED-TS            PIC X(26).
           05  TREB-APPROVED-FLAG         PIC X.
           05  TREB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREB-LIEN-FLAG             PIC X.
           05  TREB-CANCELLED-FLAG        PIC X.
           05  TREB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREB-PORT-OF-LOADING       PIC X(5).
           05  TREB-CARGO-CLASS           PIC X(4).
           05  TREB-SETTLEMENT-DATE       PIC 9(8).
           05  TREB-SETTLEMENT-DATE-R REDEFINES TREB-SETTLEMENT-DATE.
               10  TREB-YYYY  PIC 9(4).
               10  TREB-MM    PIC 99.
               10  TREB-DD    PIC 99.
           05  TREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREB-CURRENCY-CODE         PIC X(3).
           05  TREB-FILLER          PIC X(36).
