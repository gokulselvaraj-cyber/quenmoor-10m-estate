      * ==================================================================
      * COPYBOOK : RETF040W - BALTIC FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF040W.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(12).
           05  RETF-APPROVED-FLAG         PIC X.
           05  RETF-INSURED-NAME          PIC X(60).
           05  RETF-CURRENCY-CODE         PIC X(3).
           05  RETF-BROKER-REF            PIC X(14).
           05  RETF-PORT-OF-LOADING       PIC X(5).
           05  RETF-CONTACT-EMAIL         PIC X(80).
           05  RETF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETF-COUNTRY-CODE          PIC X(2).
           05  RETF-CANCELLED-FLAG        PIC X.
           05  RETF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETF-FILLER          PIC X(24).
