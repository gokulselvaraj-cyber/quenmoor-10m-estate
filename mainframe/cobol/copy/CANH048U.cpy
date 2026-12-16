      * ==================================================================
      * COPYBOOK : CANH048U - BALTIC HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH048U.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(10).
           05  CANH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANH-CONTACT-EMAIL         PIC X(80).
           05  CANH-CREATED-TS            PIC X(26).
           05  CANH-PORT-OF-DISCHARGE     PIC X(5).
           05  CANH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANH-LINE-COUNT            PIC S9(9) COMP.
           05  CANH-FILLER          PIC X(22).
