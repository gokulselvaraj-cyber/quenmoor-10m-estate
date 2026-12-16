      * ==================================================================
      * COPYBOOK : CURM02R3 - NORDIC MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM02R3.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(10).
           05  CURM-REMARKS               PIC X(120).
           05  CURM-QUANTITY              PIC S9(9) COMP.
           05  CURM-CARGO-CLASS           PIC X(4).
           05  CURM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURM-PORT-OF-LOADING       PIC X(5).
           05  CURM-BROKER-REF            PIC X(14).
           05  CURM-CANCELLED-FLAG        PIC X.
           05  CURM-COUNTRY-CODE          PIC X(2).
           05  CURM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURM-LINE-COUNT            PIC S9(9) COMP.
           05  CURM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURM-FILLER          PIC X(31).
