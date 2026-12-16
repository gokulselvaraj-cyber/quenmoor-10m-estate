      * ==================================================================
      * COPYBOOK : QUOI06PQ - NORDIC1INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI06PQ.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(10).
           05  QUOI-STATUS-CODE           PIC X(3).
           05  QUOI-LINE-COUNT            PIC S9(9) COMP.
           05  QUOI-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOI-CANCELLED-FLAG        PIC X.
           05  QUOI-CARGO-CLASS           PIC X(4).
           05  QUOI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOI-REMARKS               PIC X(120).
           05  QUOI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOI-INSURED-NAME          PIC X(60).
           05  QUOI-CURRENCY-CODE         PIC X(3).
           05  QUOI-FILLER          PIC X(30).
