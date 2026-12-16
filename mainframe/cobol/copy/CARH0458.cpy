      * ==================================================================
      * COPYBOOK : CARH0458 - BALTIC HULL CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARH0458.
           05  CARH-REC-TYPE        PIC X(2).
           05  CARH-CARRIER-NO            PIC X(12).
           05  CARH-HULL-REF              PIC X(12).
           05  CARH-QUANTITY              PIC S9(9) COMP.
           05  CARH-LINE-COUNT            PIC S9(9) COMP.
           05  CARH-SURVEYOR-REF          PIC X(12).
           05  CARH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARH-APPROVED-FLAG         PIC X.
           05  CARH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARH-REMARKS               PIC X(120).
           05  CARH-PRIORITY              PIC S9(9) COMP.
           05  CARH-CANCELLED-FLAG        PIC X.
           05  CARH-PORT-OF-DISCHARGE     PIC X(5).
           05  CARH-CURRENCY-CODE         PIC X(3).
           05  CARH-FILLER          PIC X(36).
