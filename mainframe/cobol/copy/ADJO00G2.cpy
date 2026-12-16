      * ==================================================================
      * COPYBOOK : ADJO00G2 - OFFSHORE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJO00G2.
           05  ADJO-REC-TYPE        PIC X(2).
           05  ADJO-ADJUSTER-NO           PIC X(12).
           05  ADJO-OFFSHORE-REF          PIC X(10).
           05  ADJO-APPROVED-FLAG         PIC X.
           05  ADJO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJO-CARGO-CLASS           PIC X(4).
           05  ADJO-CREATED-TS            PIC X(26).
           05  ADJO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJO-QUANTITY              PIC S9(9) COMP.
           05  ADJO-PRIORITY              PIC S9(9) COMP.
           05  ADJO-CONTACT-EMAIL         PIC X(80).
           05  ADJO-FILLER          PIC X(18).
