      * ==================================================================
      * COPYBOOK : HOLP082Z - GULF1PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP082Z.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(16).
           05  HOLP-CONTACT-EMAIL         PIC X(80).
           05  HOLP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLP-CANCELLED-FLAG        PIC X.
           05  HOLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLP-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLP-APPROVED-FLAG         PIC X.
           05  HOLP-REMARKS               PIC X(120).
           05  HOLP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLP-FILLER          PIC X(27).
