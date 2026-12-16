      * ==================================================================
      * COPYBOOK : HOLR02NZ - NORDIC REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR02NZ.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(12).
           05  HOLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLR-VESSEL-NAME           PIC X(40).
           05  HOLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLR-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLR-CONTACT-EMAIL         PIC X(80).
           05  HOLR-QUANTITY              PIC S9(9) COMP.
           05  HOLR-PORT-OF-LOADING       PIC X(5).
           05  HOLR-REMARKS               PIC X(120).
           05  HOLR-LINE-COUNT            PIC S9(9) COMP.
           05  HOLR-COUNTRY-CODE          PIC X(2).
           05  HOLR-SURVEYOR-REF          PIC X(12).
           05  HOLR-FILLER          PIC X(39).
