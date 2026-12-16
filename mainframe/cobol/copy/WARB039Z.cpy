      * ==================================================================
      * COPYBOOK : WARB039Z - IBERIA BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB039Z.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(12).
           05  WARB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARB-UPDATED-TS            PIC X(26).
           05  WARB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARB-CONTACT-EMAIL         PIC X(80).
           05  WARB-VESSEL-NAME           PIC X(40).
           05  WARB-CREATED-BY            PIC X(12).
           05  WARB-LINE-COUNT            PIC S9(9) COMP.
           05  WARB-PERIL-CODE            PIC X(4).
           05  WARB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARB-REMARKS               PIC X(120).
           05  WARB-FILLER          PIC X(39).
