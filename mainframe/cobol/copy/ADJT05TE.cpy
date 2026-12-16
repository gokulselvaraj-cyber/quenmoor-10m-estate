      * ==================================================================
      * COPYBOOK : ADJT05TE - APAC1TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT05TE.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(10).
           05  ADJT-CONTACT-EMAIL         PIC X(80).
           05  ADJT-TREATY-REF            PIC X(12).
           05  ADJT-PRIORITY              PIC S9(9) COMP.
           05  ADJT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJT-APPROVED-FLAG         PIC X.
           05  ADJT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJT-CANCELLED-FLAG        PIC X.
           05  ADJT-FILLER          PIC X(18).
