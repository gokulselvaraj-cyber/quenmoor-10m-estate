      * ==================================================================
      * COPYBOOK : HOLP05UZ - APAC1PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP05UZ.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(12).
           05  HOLP-CANCELLED-FLAG        PIC X.
           05  HOLP-STATUS-CODE           PIC X(3).
           05  HOLP-PORT-OF-LOADING       PIC X(5).
           05  HOLP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLP-CONTACT-EMAIL         PIC X(80).
           05  HOLP-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLP-CURRENCY-CODE         PIC X(3).
           05  HOLP-SURVEYOR-REF          PIC X(12).
           05  HOLP-FILLER          PIC X(27).
