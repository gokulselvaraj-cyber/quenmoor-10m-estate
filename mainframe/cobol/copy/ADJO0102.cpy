      * ==================================================================
      * COPYBOOK : ADJO0102 - EMEA OFFSHORE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJO0102.
           05  ADJO-REC-TYPE        PIC X(2).
           05  ADJO-ADJUSTER-NO           PIC X(12).
           05  ADJO-OFFSHORE-REF          PIC X(16).
           05  ADJO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJO-INSURED-NAME          PIC X(60).
           05  ADJO-CONTACT-EMAIL         PIC X(80).
           05  ADJO-PORT-OF-LOADING       PIC X(5).
           05  ADJO-UPDATED-TS            PIC X(26).
           05  ADJO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJO-CURRENCY-CODE         PIC X(3).
           05  ADJO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJO-FILLER          PIC X(18).
