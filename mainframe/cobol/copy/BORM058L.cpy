      * ==================================================================
      * COPYBOOK : BORM058L - EMEA1MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM058L.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(10).
           05  BORM-LIEN-FLAG             PIC X.
           05  BORM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORM-SETTLEMENT-DATE       PIC 9(8).
           05  BORM-SETTLEMENT-DATE-R REDEFINES BORM-SETTLEMENT-DATE.
               10  BORM-YYYY  PIC 9(4).
               10  BORM-MM    PIC 99.
               10  BORM-DD    PIC 99.
           05  BORM-COUNTRY-CODE          PIC X(2).
           05  BORM-PRIORITY              PIC S9(9) COMP.
           05  BORM-PORT-OF-DISCHARGE     PIC X(5).
           05  BORM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORM-TREATY-REF            PIC X(12).
           05  BORM-BROKER-REF            PIC X(14).
           05  BORM-CREATED-BY            PIC X(12).
           05  BORM-QUANTITY              PIC S9(9) COMP.
           05  BORM-VOYAGE-REF            PIC X(16).
           05  BORM-FILLER          PIC X(37).
