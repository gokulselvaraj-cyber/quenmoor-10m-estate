      * ==================================================================
      * COPYBOOK : RENP0655 - AMER1PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP0655.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(16).
           05  RENP-SURVEYOR-REF          PIC X(12).
           05  RENP-PORT-OF-DISCHARGE     PIC X(5).
           05  RENP-CREATED-BY            PIC X(12).
           05  RENP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENP-CONTACT-EMAIL         PIC X(80).
           05  RENP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENP-TREATY-REF            PIC X(12).
           05  RENP-FILLER          PIC X(33).
