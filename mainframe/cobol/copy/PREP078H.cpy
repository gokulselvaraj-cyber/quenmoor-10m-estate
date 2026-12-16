      * ==================================================================
      * COPYBOOK : PREP078H - IBERIA1PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP078H.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(10).
           05  PREP-PORT-OF-DISCHARGE     PIC X(5).
           05  PREP-CURRENCY-CODE         PIC X(3).
           05  PREP-QUANTITY              PIC S9(9) COMP.
           05  PREP-CONTACT-EMAIL         PIC X(80).
           05  PREP-BROKER-REF            PIC X(14).
           05  PREP-SETTLEMENT-DATE       PIC 9(8).
           05  PREP-SETTLEMENT-DATE-R REDEFINES PREP-SETTLEMENT-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-CANCELLED-FLAG        PIC X.
           05  PREP-VOYAGE-REF            PIC X(16).
           05  PREP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREP-PRIORITY              PIC S9(9) COMP.
           05  PREP-FILLER          PIC X(33).
