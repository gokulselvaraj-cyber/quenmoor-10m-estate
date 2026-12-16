      * ==================================================================
      * COPYBOOK : AUDO04M8 - LEVANT OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO04M8.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(16).
           05  AUDO-PERIL-CODE            PIC X(4).
           05  AUDO-PORT-OF-LOADING       PIC X(5).
           05  AUDO-PRIORITY              PIC S9(9) COMP.
           05  AUDO-QUANTITY              PIC S9(9) COMP.
           05  AUDO-CONTACT-EMAIL         PIC X(80).
           05  AUDO-BROKER-REF            PIC X(14).
           05  AUDO-APPROVED-FLAG         PIC X.
           05  AUDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDO-CURRENCY-CODE         PIC X(3).
           05  AUDO-FILLER          PIC X(24).
