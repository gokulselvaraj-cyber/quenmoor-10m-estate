      * ==================================================================
      * COPYBOOK : HOLP01YZ - AMER PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP01YZ.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(16).
           05  HOLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLP-QUANTITY              PIC S9(9) COMP.
           05  HOLP-CONTACT-EMAIL         PIC X(80).
           05  HOLP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLP-PORT-OF-LOADING       PIC X(5).
           05  HOLP-CANCELLED-FLAG        PIC X.
           05  HOLP-VESSEL-NAME           PIC X(40).
           05  HOLP-REMARKS               PIC X(120).
           05  HOLP-CURRENCY-CODE         PIC X(3).
           05  HOLP-FILLER          PIC X(27).
