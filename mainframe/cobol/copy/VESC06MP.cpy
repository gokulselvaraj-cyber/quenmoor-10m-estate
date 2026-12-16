      * ==================================================================
      * COPYBOOK : VESC06MP - AMER1CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC06MP.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(10).
           05  VESC-VOYAGE-REF            PIC X(16).
           05  VESC-VESSEL-NAME           PIC X(40).
           05  VESC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESC-PRIORITY              PIC S9(9) COMP.
           05  VESC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESC-PORT-OF-DISCHARGE     PIC X(5).
           05  VESC-REMARKS               PIC X(120).
           05  VESC-SETTLEMENT-DATE       PIC 9(8).
           05  VESC-SETTLEMENT-DATE-R REDEFINES VESC-SETTLEMENT-DATE.
               10  VESC-YYYY  PIC 9(4).
               10  VESC-MM    PIC 99.
               10  VESC-DD    PIC 99.
           05  VESC-INSURED-NAME          PIC X(60).
           05  VESC-FILLER          PIC X(17).
