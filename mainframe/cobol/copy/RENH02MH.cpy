      * ==================================================================
      * COPYBOOK : RENH02MH - NORDIC HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH02MH.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(12).
           05  RENH-CREATED-TS            PIC X(26).
           05  RENH-LINE-COUNT            PIC S9(9) COMP.
           05  RENH-CARGO-CLASS           PIC X(4).
           05  RENH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENH-CURRENCY-CODE         PIC X(3).
           05  RENH-VOYAGE-REF            PIC X(16).
           05  RENH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENH-APPROVED-FLAG         PIC X.
           05  RENH-QUANTITY              PIC S9(9) COMP.
           05  RENH-PORT-OF-LOADING       PIC X(5).
           05  RENH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENH-FILLER          PIC X(33).
