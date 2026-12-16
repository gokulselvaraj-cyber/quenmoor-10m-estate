      * ==================================================================
      * COPYBOOK : CEST029J - NORDIC TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST029J.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(10).
           05  CEST-BROKER-REF            PIC X(14).
           05  CEST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CEST-LINE-COUNT            PIC S9(9) COMP.
           05  CEST-SETTLEMENT-DATE       PIC 9(8).
           05  CEST-SETTLEMENT-DATE-R REDEFINES CEST-SETTLEMENT-DATE.
               10  CEST-YYYY  PIC 9(4).
               10  CEST-MM    PIC 99.
               10  CEST-DD    PIC 99.
           05  CEST-VESSEL-NAME           PIC X(40).
           05  CEST-CARGO-CLASS           PIC X(4).
           05  CEST-PORT-OF-DISCHARGE     PIC X(5).
           05  CEST-REMARKS               PIC X(120).
           05  CEST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CEST-SURVEYOR-REF          PIC X(12).
           05  CEST-CONTACT-EMAIL         PIC X(80).
           05  CEST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CEST-FILLER          PIC X(23).
