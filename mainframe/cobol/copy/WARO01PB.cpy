      * ==================================================================
      * COPYBOOK : WARO01PB - AMER OFFSHORE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARO01PB.
           05  WARO-REC-TYPE        PIC X(2).
           05  WARO-WARRANTY-NO           PIC X(12).
           05  WARO-OFFSHORE-REF          PIC X(10).
           05  WARO-VOYAGE-REF            PIC X(16).
           05  WARO-BROKER-REF            PIC X(14).
           05  WARO-CARGO-CLASS           PIC X(4).
           05  WARO-VESSEL-NAME           PIC X(40).
           05  WARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARO-CONTACT-EMAIL         PIC X(80).
           05  WARO-CREATED-BY            PIC X(12).
           05  WARO-CURRENCY-CODE         PIC X(3).
           05  WARO-QUANTITY              PIC S9(9) COMP.
           05  WARO-FILLER          PIC X(39).
