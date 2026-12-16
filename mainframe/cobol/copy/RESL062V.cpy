      * ==================================================================
      * COPYBOOK : RESL062V - APAC1LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL062V.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(16).
           05  RESL-CURRENCY-CODE         PIC X(3).
           05  RESL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESL-LINE-COUNT            PIC S9(9) COMP.
           05  RESL-LIEN-FLAG             PIC X.
           05  RESL-SURVEYOR-REF          PIC X(12).
           05  RESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESL-APPROVED-FLAG         PIC X.
           05  RESL-BROKER-REF            PIC X(14).
           05  RESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESL-PORT-OF-DISCHARGE     PIC X(5).
           05  RESL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESL-FILLER          PIC X(23).
