      * ==================================================================
      * COPYBOOK : CANB02E6 - NORDIC BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB02E6.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(10).
           05  CANB-TREATY-REF            PIC X(12).
           05  CANB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANB-LINE-COUNT            PIC S9(9) COMP.
           05  CANB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANB-COUNTRY-CODE          PIC X(2).
           05  CANB-CURRENCY-CODE         PIC X(3).
           05  CANB-CONTACT-EMAIL         PIC X(80).
           05  CANB-FILLER          PIC X(22).
