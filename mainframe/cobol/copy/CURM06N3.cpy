      * ==================================================================
      * COPYBOOK : CURM06N3 - AMER1MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM06N3.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(10).
           05  CURM-BROKER-REF            PIC X(14).
           05  CURM-PORT-OF-LOADING       PIC X(5).
           05  CURM-APPROVED-FLAG         PIC X.
           05  CURM-PRIORITY              PIC S9(9) COMP.
           05  CURM-CARGO-CLASS           PIC X(4).
           05  CURM-CONTACT-EMAIL         PIC X(80).
           05  CURM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURM-CREATED-TS            PIC X(26).
           05  CURM-COUNTRY-CODE          PIC X(2).
           05  CURM-FILLER          PIC X(31).
