      * ==================================================================
      * COPYBOOK : QUOB05VQ - APAC1BROKER QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOB05VQ.
           05  QUOB-REC-TYPE        PIC X(2).
           05  QUOB-QUOTE-NO              PIC X(12).
           05  QUOB-BROKER-REF            PIC X(10).
           05  QUOB-REMARKS               PIC X(120).
           05  QUOB-VOYAGE-REF            PIC X(16).
           05  QUOB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOB-CURRENCY-CODE         PIC X(3).
           05  QUOB-PRIORITY              PIC S9(9) COMP.
           05  QUOB-TREATY-REF            PIC X(12).
           05  QUOB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOB-APPROVED-FLAG         PIC X.
           05  QUOB-FILLER          PIC X(30).
