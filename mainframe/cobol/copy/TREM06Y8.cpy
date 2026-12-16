      * ==================================================================
      * COPYBOOK : TREM06Y8 - NORDIC1MARINE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREM06Y8.
           05  TREM-REC-TYPE        PIC X(2).
           05  TREM-TREATY-NO             PIC X(12).
           05  TREM-MARINE-REF            PIC X(16).
           05  TREM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREM-PORT-OF-DISCHARGE     PIC X(5).
           05  TREM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREM-APPROVED-FLAG         PIC X.
           05  TREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREM-CONTACT-EMAIL         PIC X(80).
           05  TREM-FILLER          PIC X(24).
