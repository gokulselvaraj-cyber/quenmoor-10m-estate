      * ==================================================================
      * COPYBOOK : QUOM0282 - NORDIC MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM0282.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(10).
           05  QUOM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOM-SURVEYOR-REF          PIC X(12).
           05  QUOM-LIEN-FLAG             PIC X.
           05  QUOM-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOM-CURRENCY-CODE         PIC X(3).
           05  QUOM-UPDATED-TS            PIC X(26).
           05  QUOM-STATUS-CODE           PIC X(3).
           05  QUOM-PRIORITY              PIC S9(9) COMP.
           05  QUOM-SETTLEMENT-DATE       PIC 9(8).
           05  QUOM-SETTLEMENT-DATE-R REDEFINES QUOM-SETTLEMENT-DATE.
               10  QUOM-YYYY  PIC 9(4).
               10  QUOM-MM    PIC 99.
               10  QUOM-DD    PIC 99.
           05  QUOM-FILLER          PIC X(18).
