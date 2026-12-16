      * ==================================================================
      * COPYBOOK : RATM075G - NORDIC1MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM075G.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(16).
           05  RATM-CARGO-CLASS           PIC X(4).
           05  RATM-BROKER-REF            PIC X(14).
           05  RATM-PORT-OF-DISCHARGE     PIC X(5).
           05  RATM-CREATED-BY            PIC X(12).
           05  RATM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATM-CANCELLED-FLAG        PIC X.
           05  RATM-PERIL-CODE            PIC X(4).
           05  RATM-VOYAGE-REF            PIC X(16).
           05  RATM-LINE-COUNT            PIC S9(9) COMP.
           05  RATM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATM-FILLER          PIC X(20).
