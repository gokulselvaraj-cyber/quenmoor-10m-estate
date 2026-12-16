      * ==================================================================
      * COPYBOOK : PAYO05BS - EMEA1OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO05BS.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(12).
           05  PAYO-INSURED-NAME          PIC X(60).
           05  PAYO-CONTACT-EMAIL         PIC X(80).
           05  PAYO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYO-LINE-COUNT            PIC S9(9) COMP.
           05  PAYO-TREATY-REF            PIC X(12).
           05  PAYO-PERIL-CODE            PIC X(4).
           05  PAYO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYO-FILLER          PIC X(32).
