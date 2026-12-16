      * ==================================================================
      * COPYBOOK : SALO06RX - NORDIC1OFFSHORE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALO06RX.
           05  SALO-REC-TYPE        PIC X(2).
           05  SALO-SALVAGE-NO            PIC X(12).
           05  SALO-OFFSHORE-REF          PIC X(10).
           05  SALO-LINE-COUNT            PIC S9(9) COMP.
           05  SALO-PORT-OF-LOADING       PIC X(5).
           05  SALO-CARGO-CLASS           PIC X(4).
           05  SALO-BROKER-REF            PIC X(14).
           05  SALO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALO-EXPIRY-DATE           PIC 9(8).
           05  SALO-EXPIRY-DATE-R REDEFINES SALO-EXPIRY-DATE.
               10  SALO-YYYY  PIC 9(4).
               10  SALO-MM    PIC 99.
               10  SALO-DD    PIC 99.
           05  SALO-APPROVED-FLAG         PIC X.
           05  SALO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALO-PORT-OF-DISCHARGE     PIC X(5).
           05  SALO-SURVEYOR-REF          PIC X(12).
           05  SALO-PERIL-CODE            PIC X(4).
           05  SALO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALO-FILLER          PIC X(37).
