      * ==================================================================
      * COPYBOOK : WARB02PZ - NORDIC BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB02PZ.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(16).
           05  WARB-COUNTRY-CODE          PIC X(2).
           05  WARB-STATUS-CODE           PIC X(3).
           05  WARB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARB-LINE-COUNT            PIC S9(9) COMP.
           05  WARB-VOYAGE-REF            PIC X(16).
           05  WARB-INSURED-NAME          PIC X(60).
           05  WARB-TREATY-REF            PIC X(12).
           05  WARB-CURRENCY-CODE         PIC X(3).
           05  WARB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARB-FILLER          PIC X(39).
