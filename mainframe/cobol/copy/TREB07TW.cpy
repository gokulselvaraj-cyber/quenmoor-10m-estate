      * ==================================================================
      * COPYBOOK : TREB07TW - GULF1BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB07TW.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(10).
           05  TREB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREB-CREATED-BY            PIC X(12).
           05  TREB-REMARKS               PIC X(120).
           05  TREB-CURRENCY-CODE         PIC X(3).
           05  TREB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREB-CONTACT-EMAIL         PIC X(80).
           05  TREB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREB-FILLER          PIC X(36).
