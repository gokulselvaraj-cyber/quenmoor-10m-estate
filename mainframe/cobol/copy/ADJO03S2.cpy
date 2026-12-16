      * ==================================================================
      * COPYBOOK : ADJO03S2 - GULF OFFSHORE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJO03S2.
           05  ADJO-REC-TYPE        PIC X(2).
           05  ADJO-ADJUSTER-NO           PIC X(12).
           05  ADJO-OFFSHORE-REF          PIC X(16).
           05  ADJO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJO-CARGO-CLASS           PIC X(4).
           05  ADJO-CANCELLED-FLAG        PIC X.
           05  ADJO-UPDATED-TS            PIC X(26).
           05  ADJO-PORT-OF-LOADING       PIC X(5).
           05  ADJO-LINE-COUNT            PIC S9(9) COMP.
           05  ADJO-CONTACT-EMAIL         PIC X(80).
           05  ADJO-PRIORITY              PIC S9(9) COMP.
           05  ADJO-FILLER          PIC X(18).
