      * ==================================================================
      * COPYBOOK : WARP01FB - APAC PROJECT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARP01FB.
           05  WARP-REC-TYPE        PIC X(2).
           05  WARP-WARRANTY-NO           PIC X(12).
           05  WARP-PROJECT-REF           PIC X(16).
           05  WARP-CREATED-TS            PIC X(26).
           05  WARP-LINE-COUNT            PIC S9(9) COMP.
           05  WARP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARP-VOYAGE-REF            PIC X(16).
           05  WARP-CONTACT-EMAIL         PIC X(80).
           05  WARP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARP-CURRENCY-CODE         PIC X(3).
           05  WARP-FILLER          PIC X(39).
