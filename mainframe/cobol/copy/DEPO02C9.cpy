      * ==================================================================
      * COPYBOOK : DEPO02C9 - NORDIC OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO02C9.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(16).
           05  DEPO-CONTACT-EMAIL         PIC X(80).
           05  DEPO-VESSEL-NAME           PIC X(40).
           05  DEPO-CREATED-TS            PIC X(26).
           05  DEPO-LINE-COUNT            PIC S9(9) COMP.
           05  DEPO-CURRENCY-CODE         PIC X(3).
           05  DEPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPO-VOYAGE-REF            PIC X(16).
           05  DEPO-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPO-TREATY-REF            PIC X(12).
           05  DEPO-FILLER          PIC X(25).
