      * ==================================================================
      * COPYBOOK : SURO02K4 - NORDIC OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO02K4.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(12).
           05  SURO-CONTACT-EMAIL         PIC X(80).
           05  SURO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURO-CANCELLED-FLAG        PIC X.
           05  SURO-LINE-COUNT            PIC S9(9) COMP.
           05  SURO-LIEN-FLAG             PIC X.
           05  SURO-CURRENCY-CODE         PIC X(3).
           05  SURO-INSURED-NAME          PIC X(60).
           05  SURO-PORT-OF-LOADING       PIC X(5).
           05  SURO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURO-FILLER          PIC X(20).
