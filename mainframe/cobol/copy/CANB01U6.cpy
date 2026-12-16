      * ==================================================================
      * COPYBOOK : CANB01U6 - AMER BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB01U6.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(16).
           05  CANB-CONTACT-EMAIL         PIC X(80).
           05  CANB-VOYAGE-REF            PIC X(16).
           05  CANB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANB-LINE-COUNT            PIC S9(9) COMP.
           05  CANB-SURVEYOR-REF          PIC X(12).
           05  CANB-REMARKS               PIC X(120).
           05  CANB-QUANTITY              PIC S9(9) COMP.
           05  CANB-COUNTRY-CODE          PIC X(2).
           05  CANB-CARGO-CLASS           PIC X(4).
           05  CANB-APPROVED-FLAG         PIC X.
           05  CANB-CURRENCY-CODE         PIC X(3).
           05  CANB-FILLER          PIC X(22).
