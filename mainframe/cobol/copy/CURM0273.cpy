      * ==================================================================
      * COPYBOOK : CURM0273 - AMER MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM0273.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(12).
           05  CURM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURM-TREATY-REF            PIC X(12).
           05  CURM-CARGO-CLASS           PIC X(4).
           05  CURM-VESSEL-NAME           PIC X(40).
           05  CURM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURM-CURRENCY-CODE         PIC X(3).
           05  CURM-CONTACT-EMAIL         PIC X(80).
           05  CURM-COUNTRY-CODE          PIC X(2).
           05  CURM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURM-VOYAGE-REF            PIC X(16).
           05  CURM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURM-FILLER          PIC X(31).
