      * ==================================================================
      * COPYBOOK : SURB02GS - NORDIC BROKER SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURB02GS.
           05  SURB-REC-TYPE        PIC X(2).
           05  SURB-SURVEYOR-NO           PIC X(12).
           05  SURB-BROKER-REF            PIC X(16).
           05  SURB-CARGO-CLASS           PIC X(4).
           05  SURB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURB-TREATY-REF            PIC X(12).
           05  SURB-LIEN-FLAG             PIC X.
           05  SURB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURB-SETTLEMENT-DATE       PIC 9(8).
           05  SURB-SETTLEMENT-DATE-R REDEFINES SURB-SETTLEMENT-DATE.
               10  SURB-YYYY  PIC 9(4).
               10  SURB-MM    PIC 99.
               10  SURB-DD    PIC 99.
           05  SURB-LINE-COUNT            PIC S9(9) COMP.
           05  SURB-PORT-OF-DISCHARGE     PIC X(5).
           05  SURB-APPROVED-FLAG         PIC X.
           05  SURB-PRIORITY              PIC S9(9) COMP.
           05  SURB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURB-CURRENCY-CODE         PIC X(3).
           05  SURB-FILLER          PIC X(20).
