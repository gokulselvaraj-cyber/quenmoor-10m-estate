      * ==================================================================
      * COPYBOOK : PREO00AH - OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO00AH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(10).
           05  PREO-STATUS-CODE           PIC X(3).
           05  PREO-CONTACT-EMAIL         PIC X(80).
           05  PREO-BROKER-REF            PIC X(14).
           05  PREO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREO-TREATY-REF            PIC X(12).
           05  PREO-SETTLEMENT-DATE       PIC 9(8).
           05  PREO-SETTLEMENT-DATE-R REDEFINES PREO-SETTLEMENT-DATE.
               10  PREO-YYYY  PIC 9(4).
               10  PREO-MM    PIC 99.
               10  PREO-DD    PIC 99.
           05  PREO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREO-EFFECTIVE-DATE        PIC 9(8).
           05  PREO-EFFECTIVE-DATE-R REDEFINES PREO-EFFECTIVE-DATE.
               10  PREO-YYYY  PIC 9(4).
               10  PREO-MM    PIC 99.
               10  PREO-DD    PIC 99.
           05  PREO-CREATED-BY            PIC X(12).
           05  PREO-QUANTITY              PIC S9(9) COMP.
           05  PREO-FILLER          PIC X(33).
