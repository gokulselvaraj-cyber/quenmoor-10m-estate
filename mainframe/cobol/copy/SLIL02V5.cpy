      * ==================================================================
      * COPYBOOK : SLIL02V5 - IBERIA LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL02V5.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(10).
           05  SLIL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIL-BROKER-REF            PIC X(14).
           05  SLIL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIL-EXPIRY-DATE           PIC 9(8).
           05  SLIL-EXPIRY-DATE-R REDEFINES SLIL-EXPIRY-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-CONTACT-EMAIL         PIC X(80).
           05  SLIL-STATUS-CODE           PIC X(3).
           05  SLIL-PORT-OF-LOADING       PIC X(5).
           05  SLIL-SETTLEMENT-DATE       PIC 9(8).
           05  SLIL-SETTLEMENT-DATE-R REDEFINES SLIL-SETTLEMENT-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIL-FILLER          PIC X(33).
